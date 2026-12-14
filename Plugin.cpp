#include <juce_audio_processors/juce_audio_processors.h>
#include "Echo.h"
#include "Preset.h"
namespace j=juce;
using State=j::AudioProcessorValueTreeState;
const char* names[]={"Mode","Clock","Division","Routing","Time","Feedback","Mix","Low cut","High cut","Drive","Wow","Flutter","Width","Output gain"};
const j::StringArray options[]={{"Classic tape","Clean digital","Dub space","Modern stereo"},{"Free","BPM sync"},{"1/16","1/8 triplet","1/8","1/8 dotted","1/4","1/4 dotted","1/2","1 bar (4/4)"},{"Normal","Ping-pong"}};
State::ParameterLayout layout(){
    State::ParameterLayout l;
    for(int k=0;k<Count;++k){
        j::ParameterID id{names[k],1};
        if(k<Time) l.add(std::make_unique<j::AudioParameterChoice>(id,names[k],options[k],int(factory[0][k])));
        else {
            j::NormalisableRange<float> r(0,100,1);
            if(k==Time) r={5,2000,1,.5f};
            if(k==OutputGain) r={-36.f,12.f,.1f};
            if(k==Feedback) r.end=95;
            if(k==LowCut) r={20,1800,1,.5f};
            if(k==HighCut) r={2000,20000,1,.65f};
            l.add(std::make_unique<j::AudioParameterFloat>(id,names[k],r,factory[0][k]));
        }
    }
    return l;
}
struct AlphaEcho : j::AudioProcessor {
    State state{*this,nullptr,"AlphaEcho",layout()};
    std::atomic<float>* values[Count];
    std::atomic<float> peaks[2]{};
    Echo engine;
    AlphaEcho():AudioProcessor(BusesProperties().withInput("In",j::AudioChannelSet::stereo(),true)
                        .withOutput("Out",j::AudioChannelSet::stereo(),true)){
        for(int k=0;k<Count;++k) values[k]=state.getRawParameterValue(names[k]);
    }
    bool isBusesLayoutSupported(const BusesLayout& b) const override {
        auto o=b.getMainOutputChannelSet();
        return o==b.getMainInputChannelSet() && (o==j::AudioChannelSet::mono()||o==j::AudioChannelSet::stereo());
    }
    void prepareToPlay(double sr,int) override { engine.prepare(sr); }
    void releaseResources() override {}
    void reset() override {engine.reset();}
    void processBlock(j::AudioBuffer<float>& b,j::MidiBuffer&) override {
        j::ScopedNoDenormals guard;
        Settings s;
        for(int k=0;k<Count;++k) s[k]=values[k]->load();
        double bpm=120;
        if(auto* h=getPlayHead()) if(auto p=h->getPosition()) if(auto t=p->getBpm()) if(*t>0) bpm=*t;
        if(!b.getNumChannels() || !b.getNumSamples()) return;
        engine.process(b.getWritePointer(0),b.getNumChannels()>1?b.getWritePointer(1):nullptr,b.getNumSamples(),s,bpm);
        for(int c=0;c<2;++c){
            float peak=b.getMagnitude(c%b.getNumChannels(),0,b.getNumSamples());
            if(peak>peaks[c].load()) peaks[c].store(peak);
        }
    }
    const j::String getName() const override {return "Alpha Echo";}
    double getTailLengthSeconds() const override {
        double delay=values[Sync]->load()?8.:values[Time]->load()*.001;
        double gain=std::max(.001,values[Feedback]->load()*.01);
        return (delay*1.25+.01)*(1+std::ceil(std::log(.0001)/std::log(gain)));}
    bool acceptsMidi() const override {return false;}
    bool producesMidi() const override {return false;}
    int getNumPrograms() override {return 1;}
    int getCurrentProgram() override {return 0;}
    void setCurrentProgram(int) override {}
    const j::String getProgramName(int) override {return {};}
    void changeProgramName(int,const j::String&) override {}
    void getStateInformation(j::MemoryBlock& b) override {copyXmlToBinary(*state.copyState().createXml(),b);}
    void setStateInformation(const void* data,int n) override {
        if(auto xml=getXmlFromBinary(data,n)) if(xml->hasTagName("AlphaEcho") || xml->hasTagName("OrbitFour")) { xml->setTagName("AlphaEcho"); auto tree=j::ValueTree::fromXml(*xml);
            if(!tree.getChildWithProperty("id", names[OutputGain]).isValid()){
                j::ValueTree gain("PARAM");
                gain.setProperty("id", names[OutputGain], nullptr);
                gain.setProperty("value", 0.f, nullptr);
                tree.appendChild(gain, nullptr);
            }
            state.replaceState(tree); }
    }
    bool hasEditor() const override {return true;}
    j::AudioProcessorEditor* createEditor() override;
};

struct Panel : j::AudioProcessorEditor, private j::Timer {
    AlphaEcho& fx;
    j::ComboBox boxes[4], presets;
    j::Slider knobs[10];
    j::TextButton save{"Save as"}, open{"Open"};
    std::unique_ptr<State::ComboBoxAttachment> choices[4];
    std::unique_ptr<State::SliderAttachment> sliders[10];
    std::unique_ptr<j::FileChooser> chooser;
    float levels[2]{};
    j::Colour mint{0xff78e3c4}, amber{0xffffaf72};
    explicit Panel(AlphaEcho& f):AudioProcessorEditor(f),fx(f){
        setSize(760,500);
        addAndMakeVisible(presets);
        presets.setBounds(313,20,208,30);
        presets.setTextWhenNothingSelected("Factory presets");
        presets.addItemList({"01   Amber reel","02   Glass quarter","03   Kingston dusk","04   Wide field"},1);
        presets.onChange=[this]{
            int i=presets.getSelectedItemIndex();
            if(i<0) return;
            for(int k=0;k<Count;++k){
                auto* p=fx.state.getParameter(names[k]);
                p->beginChangeGesture();
                p->setValueNotifyingHost(p->convertTo0to1(factory[i][k]));
                p->endChangeGesture();
            }
            presets.setSelectedId(0,j::dontSendNotification);
        };
        for(auto* button:{&open,&save}){
            addAndMakeVisible(button);
            button->setBounds(button==&open?531:633,20,94,30);
            button->onClick=[this,button]{fileDialog(button==&save);};
        }
        for(int k=0;k<4;++k){
            auto& b=boxes[k];
            addAndMakeVisible(b);
            b.setBounds(32+178*k,102,162,32);
            b.addItemList(options[k],1);
            b.setColour(j::ComboBox::textColourId,k?j::Colours::white:mint);
            choices[k]=std::make_unique<State::ComboBoxAttachment>(fx.state,names[k],b);
        }
        for(int i=0;i<10;++i){
            auto& a=knobs[i]; int k=i+Time;
            addAndMakeVisible(a);
            a.setBounds(26+142*(i%5),174+138*(i/5),140,106);
            a.setSliderStyle(j::Slider::RotaryHorizontalVerticalDrag);
            a.setTextBoxStyle(j::Slider::TextBoxBelow,false,104,22);
            a.setColour(j::Slider::rotarySliderFillColourId,i<3?mint:amber);
            a.setColour(j::Slider::thumbColourId,j::Colours::white);
            a.setColour(j::Slider::textBoxOutlineColourId,j::Colours::transparentBlack);
            sliders[i]=std::make_unique<State::SliderAttachment>(fx.state,names[k],a);
            a.setTextValueSuffix(k==OutputGain?" dB":k==Time?" ms":k==LowCut||k==HighCut?" Hz":" %");
        }
        startTimerHz(30);
    }
    void fileDialog(bool writing){
        using F=j::FileBrowserComponent;
        chooser=std::make_unique<j::FileChooser>(writing?"Save preset":"Load preset",j::File{},writing?"*.alphaecho":"*.alphaecho;*.orbit",false);
        chooser->launchAsync(F::canSelectFiles|(writing?F::saveMode:F::openMode),
            [this,writing](const j::FileChooser& dialog){
                auto file=dialog.getResult();
                if(file==j::File{}) return;
                j::MemoryBlock b;
                if(writing){
                    fx.getStateInformation(b);
                    if(saveNewPreset(std::filesystem::u8path(file.getFullPathName().toRawUTF8()), b.getData(), b.getSize())) return;
                } else if(file.getSize()<65536 && file.loadFileAsData(b)){
                    if(auto xml=j::AudioProcessor::getXmlFromBinary(b.getData(),int(b.getSize())))
                        if(xml->hasTagName("AlphaEcho") || xml->hasTagName("OrbitFour")){
                            fx.setStateInformation(b.getData(),int(b.getSize())); return;
                        }
                }
                j::AlertWindow::showMessageBoxAsync(j::MessageBoxIconType::WarningIcon,"Alpha Echo",writing?"Choose a new filename in a writable folder. Existing presets cannot be replaced.":"Could not read preset.");
            });
    }
    void timerCallback() override {
        for(int c=0;c<2;++c) levels[c]=std::max(levels[c]*.89f,fx.peaks[c].exchange(0));
        knobs[0].setEnabled(boxes[Sync].getSelectedId()==1);
        boxes[Division].setEnabled(!knobs[0].isEnabled());
        knobs[8].setEnabled(boxes[Mode].getSelectedId()==4);
        repaint(315,437,130,42);
    }
    void paint(j::Graphics& g) override {
        g.fillAll(j::Colour(0xff111820));
        g.setColour(mint);
        g.drawEllipse(32,19,32,32,2);
        g.fillEllipse(54,18,9,9);
        g.setFont(j::Font(24,j::Font::bold));
        g.drawText("ALPHA ECHO",78,14,220,42,j::Justification::centredLeft);
        g.setColour(j::Colour(0xff1b2631));
        g.fillRoundedRectangle(16,68,728,419,14);
        g.setFont(j::Font(14,j::Font::bold));
        g.setColour(j::Colour(0xffc5d1db));
        for(int k=0;k<4;++k) g.drawText(names[k],32+178*k,77,154,22,j::Justification::centredLeft);
        for(int i=0;i<10;++i) g.drawText(names[i+Time],26+142*(i%5),154+138*(i/5),140,22,j::Justification::centred);
        for(int c=0;c<2;++c){
            float db=j::Decibels::gainToDecibels(levels[c],-60.f);
            for(int i=0;i<20;++i){
                g.setColour(db>-60+3*i?(i==19?amber:mint):j::Colour(0xff344453));
                g.fillRect(330+i*5,440+c*18,4,12);
            }
        }
    }
};
j::AudioProcessorEditor* AlphaEcho::createEditor(){return new Panel(*this);}
j::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new AlphaEcho();}

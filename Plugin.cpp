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
    const j::String getName() const override {return "Alpha Echo Studio";}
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

struct StudioSkin final : j::LookAndFeel_V4 {
    StudioSkin(){
        auto paper=j::Colour(0xfff2f2ef), dark=j::Colour(0xff292b2d), edge=j::Colour(0xff595b5d);
        setColour(j::ComboBox::backgroundColourId,dark);
        setColour(j::ComboBox::outlineColourId,edge);
        setColour(j::ComboBox::arrowColourId,paper);
        setColour(j::TextButton::buttonColourId,j::Colour(0xff494b4d));
        setColour(j::TextButton::textColourOffId,paper);
        setColour(j::Slider::textBoxTextColourId,paper);
        setColour(j::Slider::textBoxBackgroundColourId,dark);
        setColour(j::PopupMenu::backgroundColourId,dark);
        setColour(j::PopupMenu::highlightedBackgroundColourId,j::Colour(0xff785331));
    }
    void drawRotarySlider(j::Graphics& g,int x,int y,int w,int h,float t,float a,float b,j::Slider& s) override {
        float cx=x+w*.5f,cy=y+h*.5f,r=.5f*std::min(w,h)-5,theta=a+t*(b-a);
        auto accent=s.findColour(j::Slider::rotarySliderFillColourId).withMultipliedAlpha(s.isEnabled()?1.f:.28f);
        auto ring=[&](float start,float end,j::Colour col){
            j::Path path; path.addCentredArc(cx,cy,r,r,0,start,end,true);
            g.setColour(col);g.strokePath(path,j::PathStrokeType(3.2f,j::PathStrokeType::curved,j::PathStrokeType::rounded));
        };
        ring(a,b,j::Colour(0xff222426));
        if(t>0)ring(a,theta,accent);
        g.setColour(j::Colour(0xff484a4c));g.fillEllipse(cx-r+4,cy-r+4,2*r-8,2*r-8);
        g.setColour(s.isEnabled()?j::Colours::white:j::Colours::grey);
        g.drawLine(cx+4*std::sin(theta),cy-4*std::cos(theta),cx+(r-5)*std::sin(theta),cy-(r-5)*std::cos(theta),2.f);
    }
};
struct Panel : j::AudioProcessorEditor, private j::Timer {
    StudioSkin skin;
    float history[2][118]{}; int head=0,lastMode=-1,lastClock=-1;
    AlphaEcho& fx;
    j::ComboBox boxes[4], presets;
    j::Slider knobs[10];
    j::TextButton save{"Save as"}, open{"Open"};
    std::unique_ptr<State::ComboBoxAttachment> choices[4];
    std::unique_ptr<State::SliderAttachment> sliders[10];
    std::unique_ptr<j::FileChooser> chooser;
    float levels[2]{};
    j::Colour mint{0xff83daca}, amber{0xffffa44d};
    explicit Panel(AlphaEcho& f):AudioProcessorEditor(f),fx(f){
        setLookAndFeel(&skin); setSize(920,268);
        addAndMakeVisible(presets);
        presets.setBounds(510,7,218,28);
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
            button->setBounds(button==&open?738:826,7,80,28);
            button->onClick=[this,button]{fileDialog(button==&save);};
        }
        for(int k=0;k<4;++k){
            auto& b=boxes[k];
            addAndMakeVisible(b);
            b.setBounds(14+136*k,70,128,29);
            b.addItemList(options[k],1);
            b.setColour(j::ComboBox::textColourId,k?j::Colours::white:mint);
            choices[k]=std::make_unique<State::ComboBoxAttachment>(fx.state,names[k],b);
        }
        for(int i=0;i<10;++i){
            auto& a=knobs[i]; int k=i+Time;
            addAndMakeVisible(a);
            a.setBounds(15+90*i,143,80,88);
            a.setSliderStyle(j::Slider::RotaryHorizontalVerticalDrag);
            a.setTextBoxStyle(j::Slider::TextBoxBelow,false,80,21);
            a.setColour(j::Slider::rotarySliderFillColourId,i==3||i==4||i==8?mint:amber);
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
        for(int c=0;c<2;++c) history[c][head]=levels[c];
        head=(head+1)%118; repaint(566,50,340,55);
        if(lastMode!=boxes[Mode].getSelectedId()||lastClock!=boxes[Sync].getSelectedId()){lastMode=boxes[Mode].getSelectedId(); lastClock=boxes[Sync].getSelectedId(); repaint();}
    }
    ~Panel() override {stopTimer();setLookAndFeel(nullptr);}
    void paint(j::Graphics& g) override {
        auto ink=j::Colour(0xff202224), light=j::Colour(0xffececea), soft=j::Colour(0xffc3c5c7);
        g.fillAll(j::Colour(0xff383a3c));
        g.setColour(ink);g.fillRect(0,0,920,42);
        g.setColour(amber);
        for(int i=0;i<4;++i)g.fillRect(16+i*5,10+i*3,3,22-i*6);
        auto label=[&](j::String str,int x,int y,int w,int h,float size,j::Colour colour,bool centre=false){
            g.setColour(colour);g.setFont(j::Font(size,j::Font::bold));
            g.drawText(str,x,y,w,h,centre?j::Justification::centred:j::Justification::centredLeft);
        };
        label("Alpha Echo",46,0,125,42,20,light);
        label("STUDIO",164,1,72,42,12,amber);
        for(int k=0;k<4;++k)label(names[k],14+k*136,49,127,18,13,soft);
        g.setColour(ink);g.fillRoundedRectangle(566,50,340,55,3.f);
        for(int c=0;c<2;++c){
            label(c?"R":"L",574,54+c*22,16,22,12,soft);
            for(int i=0;i<118;++i){
                float v=history[c][(head+i)%118];
                int h=j::jlimit(1,17,int(17*j::jlimit(0.f,1.f,1+j::Decibels::gainToDecibels(v,-54.f)/54)));
                g.setColour(h==1?j::Colour(0xff424447):c?mint:amber);
                g.fillRect(592+i*2,65+c*22-h/2,1,h);
            }
            for(int i=0;i<15;++i){
                g.setColour(levels[c]>j::Decibels::decibelsToGain(-45.f+3*i)?(i>12?amber:mint):j::Colour(0xff424447));
                g.fillRect(837+i*4,59+c*22,3,12);
            }
        }
        g.setColour(ink);g.fillRect(12,114,896,1);
        for(int i=0;i<10;++i){
            int x=10+90*i;
            if(i==3||i==5||i==8){g.setColour(ink);g.fillRect(x,124,1,107);}
            label(names[i+Time],x,122,90,20,14,knobs[i].isEnabled()?light:j::Colours::grey,true);
        }
        g.setColour(ink);g.fillRect(0,242,920,26);
        label(boxes[Sync].getSelectedId()==2?"HOST SYNC":"FREE TIME",15,242,140,26,12,amber);
        label(boxes[Mode].getSelectedId()==4?"Width offsets left and right delay times":"Width is available in Modern stereo",154,242,480,26,12,soft);
        label("STEREO LINK   /   -0.5 dBFS",737,242,176,26,12,mint);
    }
};
j::AudioProcessorEditor* AlphaEcho::createEditor(){return new Panel(*this);}
j::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new AlphaEcho();}

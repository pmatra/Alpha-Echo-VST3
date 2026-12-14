#include <algorithm>
#include <windows.h>
#include <cstdio>
#include <cmath>
#include <cassert>
#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/base/ipluginbase.h"
int main(){
 using namespace Steinberg;
 HMODULE m=LoadLibraryA("Alpha Echo Studio.vst3");
 if(!m){printf("load error %lu\n",GetLastError());return 1;}
 auto start=(bool(*)())GetProcAddress(m,"InitDll");
 auto stop=(bool(*)())GetProcAddress(m,"ExitDll");
 auto get=(IPluginFactory*(*)())GetProcAddress(m,"GetPluginFactory");
 if(!get||!start||!stop||!start())return 2;
 auto f=get();
 if(!f)return 3;
 int n=f->countClasses();
 for(int i=0;i<n;i++){
 PClassInfo c{};
 f->getClassInfo(i,&c);
 printf("%s %s\n",c.name,c.category);
 if(!strcmp(c.category,kVstAudioEffectClass)){
    using namespace Steinberg::Vst;
    IComponent* comp=nullptr;
    assert(f->createInstance(c.cid,INLINE_UID_OF(IComponent),(void**)&comp)==kResultOk);
    assert(comp->initialize(nullptr)==kResultOk);
    IAudioProcessor* proc=nullptr;
    assert(comp->queryInterface(INLINE_UID_OF(IAudioProcessor),(void**)&proc)==kResultOk);
    ProcessSetup setup{kRealtime,kSample32,512,48000};
    assert(proc->setupProcessing(setup)==kResultOk);
    comp->activateBus(kAudio,kInput,0,true);
    comp->activateBus(kAudio,kOutput,0,true);
    assert(comp->setActive(true)==kResultOk);
    proc->setProcessing(true);
    float l[512]{},r[512]{},outL[512]{},outR[512]{};
    float* input[]={l,r}; float* output[]={outL,outR};
    AudioBusBuffers in{},out{};
    in.numChannels=out.numChannels=2;
    in.channelBuffers32=input;out.channelBuffers32=output;
    ProcessData d{};
    d.numSamples=512;d.numInputs=d.numOutputs=1;d.inputs=&in;d.outputs=&out;
    l[0]=4;r[0]=2;
    float tail=0;
    for(int b=0;b<100;++b){
        assert(proc->process(d)==kResultOk);
        if(!b) assert(outL[0]>.94f);
        for(float x:outL){
            assert(std::isfinite(x)&&std::abs(x)<.944062f);
            if(b>1)tail=std::max(tail,std::abs(x));
        }
        l[0]=r[0]=0;
    }
    printf("Echo peak %f\n",tail);
    assert(tail>.001f);
    proc->setProcessing(false);comp->setActive(false);proc->release();
    comp->terminate();comp->release();
 }

 }
 f->release();
 stop();
 FreeLibrary(m);
 return n<1;
}



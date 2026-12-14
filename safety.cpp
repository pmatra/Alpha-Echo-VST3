#include "Echo.h"
#include "Preset.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <chrono>
int main(){
    namespace fs=std::filesystem;
    auto dir=fs::temp_directory_path()/("AlphaEcho-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    assert(fs::create_directory(dir));
    assert(saveNewPreset(dir/"voice","first",5));
    assert(!saveNewPreset(dir/"voice.txt","other",5));
    assert(!saveNewPreset(dir/"voice.alphaecho","other",5));
    std::string data;
    std::ifstream(dir/"voice.alphaecho")>>data;
    assert(data=="first");
    fs::remove(dir/"voice.alphaecho");
    fs::remove(dir);
    Echo e;
    e.prepare(48000);
    Settings s=factory[1];
    s[Sync]=0; s[Feedback]=0; s[Mix]=100; s[Time]=50;
    float last=0,delta=0;
    for(int n=0;n<96000;++n){
        float x=.4f*std::sin(n*.057595865);
        if(n>24000 && n%317==0) s[Time]=float(10+n%425);
        e.process(&x,nullptr,1,s,120);
        if(n>24000) delta=std::max(delta,std::abs(x-last));
        last=x;
    }
    std::cout<<"Automation max step "<<delta<<std::endl;
    assert(delta<.026f);
    for(auto preset:factory){
        e.reset();
        preset[Time]=5; preset[Sync]=0; preset[Feedback]=95;
        preset[OutputGain]=12; preset[Mix]=65;
        float l[256],r[256];
        float peak=0,tail=0;
        for(int i=0;i<1000;++i){
            for(int k=0;k<256;++k){
                l[k]=i<400?8*std::sin(.0576f*(k+256*i)):0;
                r[k]=l[k]*.25f;
            }
            if(!i) l[0]=NAN;
            e.process(l,r,256,preset,120);
            for(auto channel:{l,r}) for(int k=0;k<256;++k){
                assert(std::isfinite(channel[k]));
                peak=std::max(peak,std::abs(channel[k]));
                if(i>980) tail=std::max(tail,std::abs(channel[k]));
            }
        }
        std::cout<<"Peak "<<peak<<" tail "<<tail<<std::endl;
        assert(peak<=.944062f && peak>.94f && tail<.001f);
    }
}

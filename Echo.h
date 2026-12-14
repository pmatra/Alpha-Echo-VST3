#pragma once
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>

enum Control { Mode, Sync, Division, Ping, Time, Feedback, Mix, LowCut, HighCut, Drive, Wow, Flutter, Width, Count };
using Settings = std::array<float, Count>;
constexpr Settings factory[] = {
 {0,0,4,0,340,44,32,90,7600,26,24,14,100},
 {1,1,4,0,375,30,25,20,20000,0,0,0,100},
 {2,1,3,1,490,72,42,240,4600,48,33,18,100},
 {3,1,2,1,280,46,36,110,14500,0,0,0,78}
};
class Echo {
    std::vector<float> line[2];
    int pos=0, size=0;
    double rate=0, slow=0, fast=0;
    float lp[2]{}, hp[2]{}, smooth=0;
    Settings s{};
    bool first=true;
    float read(int c, float delay) const {
        delay=std::clamp(delay,1.f,float(size-2));
        int n=int(delay), i=pos-n;
        if(i<0) i+=size;
        return line[c][i]+(delay-n)*(line[c][i?i-1:size-1]-line[c][i]);
    }
public:
    void prepare(double sr) {
        rate=sr;
        size=int(sr*10+sr*.01)+4;
        smooth=float(1-std::exp(-1/(.018*sr)));
        for(auto& v:line) v.assign(size,0);
        reset();
    }
    void reset() {
        for(auto& v:line) std::fill(v.begin(),v.end(),0);
        pos=0; slow=fast=0; first=true;
        lp[0]=lp[1]=hp[0]=hp[1]=0;
    }
    void process(float* left,float* right,int frames, Settings target,double bpm) {
        constexpr float beats[]={.25f,1.f/3,.5f,.75f,1,1.5f,2,4};
        if(target[Sync]) target[Time]=float(60000*beats[int(target[Division])] / std::clamp(bpm,30.,999.));
        int mode=int(target[Mode]);
        if(mode==0 || mode==2) {
            target[Drive]+=mode==0?16:24;
            target[Wow]+=12; target[Flutter]+=6;
            target[HighCut]=std::min(target[HighCut],mode==0?9500.f:5800.f);
        }
        target[Mode]=mode==2;
        target[Sync]=mode==3;
        if(!right) target[Ping]=target[Sync]=0;
        for(int i:{LowCut,HighCut})
            target[i]=float(1-std::exp(-6.2831853*target[i]/rate));
        if(first && frames) { s=target; first=false; }
        for(int i=0;i<frames;++i) {
            for(int k=0;k<Count;++k) s[k]+=smooth*(target[k]-s[k]);
            float motion=float(.032*s[Wow]*std::sin(slow)+.004*s[Flutter]*std::sin(fast));
            slow+=2.32478/rate; fast+=39.584/rate;
            if(slow>=6.283185307) slow-=6.283185307;
            if(fast>=6.283185307) fast-=6.283185307;
            float in[]={left[i],right?right[i]:left[i]}, wet[2];
            for(int c=0;c<2;++c) {
                float d=float(rate*.001*(s[Time]+motion));
                float main=read(c,d);
                float dub=.54f*main+.29f*read(c,d*.667f)+.17f*read(c,d*.375f);
                float stereo=read(c,d*(1+(c?1:-1)*.0025f*s[Width]));
                float x=main+s[Mode]*(dub-main)+s[Sync]*(stereo-main);
                lp[c]+=s[HighCut]*(x-lp[c]);
                hp[c]+=s[LowCut]*(lp[c]-hp[c]);
                wet[c]=lp[c]-hp[c];
            }
            for(int c=0;c<2;++c) {
                float feed=in[c]+s[Ping]*((c?0.f:.5f*(in[0]+in[1]))-in[c]);
                float x=feed+.01f*s[Feedback]*(wet[c]+s[Ping]*(wet[1-c]-wet[c]));
                float gain=.048f*s[Drive];
                line[c][pos]=gain>.0001f?std::tanh(gain*x)/gain:x;
                if(!c || right) (c?right:left)[i]=in[c]+.01f*s[Mix]*(wet[c]-in[c]);
            }
            if(++pos==size) pos=0;
        }
    }
};

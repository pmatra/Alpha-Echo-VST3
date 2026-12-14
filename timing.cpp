#include "Echo.h"
#include <cassert>
#include <iostream>

int main(){
    const int sr=48000;
    Echo e;
    e.prepare(sr);
    Settings s=factory[3];
    s[Division]=7;
    s[Ping]=s[Feedback]=0;
    s[Mix]=s[Width]=100;
    std::vector<float> left(11*sr),right(11*sr);
    left[0]=right[0]=1;
    e.process(left.data(),right.data(),int(left.size()),s,30);
    auto onset=[](const auto& x){
        return std::find_if(x.begin(),x.end(),[](float a){return std::abs(a)>.001f;})-x.begin();
    };
    std::cout<<onset(left)<<" "<<onset(right)<<std::endl;
    assert(onset(left)==6*sr && onset(right)==10*sr);
    e.reset();
    std::fill(left.begin(),left.end(),0);
    left[0]=1;
    e.process(left.data(),nullptr,int(left.size()),s,30);
    assert(onset(left)==8*sr);
}

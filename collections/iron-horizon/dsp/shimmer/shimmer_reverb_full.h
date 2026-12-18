#pragma once
namespace reyfx {
class ShimmerGain {public:std::array<uint32_t,18>w{};std::array<float,64>buffer{};
 float f(unsigned i)const{return hall_native::hfFloat(w[i]);}void put(unsigned i,float v){w[i]=hall_native::hfBits(v);}
 void target(float v){put(5,v);w[8]=0;}
 void reset(){w[8]=0;put(13,f(11)*f(5)-(((f(11)+f(10))*f(5))/(f(12)+1.f))*f(12));}
 void update(unsigned n){if(n>64||!n)throw std::invalid_argument("Hall gain span");w[3]=n;const auto mode=w[8];if(mode==3){w[8]=4;return;}if(mode==4)return;if(mode==0){for(unsigned i=0;i<n;++i){const float y=f(5)*f(10)+f(13);put(13,f(5)*f(11)-y*f(12));buffer[i]=y;}put(7,buffer[n-1]);put(6,buffer[n-1]);if(std::abs(buffer[n-1]-f(5))<=.0010000000474974513f){w[8]=1;w[9]=0;}return;}if(mode==1)w[8]=2;const unsigned total=unsigned(std::round(f(1)*.0010000000474974513f)),count=std::min(n,total-w[9]);for(unsigned i=0;i<count;++i){const float pos=float(w[9]++)/float(total-1);buffer[i]=(1.f-pos)*f(6)+pos*f(5);}for(unsigned i=count;i<n;++i)buffer[i]=f(5);if(w[9]>=total)w[8]=3;put(7,buffer[n-1]);put(13,f(11)*f(7)-(((f(11)+f(10))*f(7))/(f(12)+1.f))*f(12));}
 float apply(float x,unsigned i)const{return x*(w[8]==4?f(5):buffer[i]);}
};

class ShimmerReverbFullRaw {public:ShimmerReverbCore core;std::array<ShimmerGain,2>gains;
 void prepare(float r){core.prepare(r);const ShimmerBank*b=nullptr;for(const auto&q:shimmerBanks)if(float(q.rate)==r)b=&q;if(!b)throw std::invalid_argument("Shimmer mix rate");for(unsigned c=0;c<2;++c)std::copy_n(b->words.begin()+408+c*18,18,gains[c].w.begin());}
 void rawSet(unsigned c,unsigned i,float v){if(c||!std::isfinite(v))throw std::invalid_argument("Shimmer stereo control");if(i<6)core.set(i,v);else if(i==6){const float angle=(v*3.1415927410125732f)*.5f;gains[0].target(std::cos(angle));gains[1].target(std::sin(angle));}else throw std::invalid_argument("Shimmer control");}
 void reset(){core.reset();gains[0].reset();}
 void process(float*a,unsigned n){for(unsigned start=0;start<n;start+=64){const unsigned k=std::min(64u,n-start);std::array<float,128>dry{};std::copy_n(a+start*2,k*2,dry.begin());core.process(a+start*2,k);for(auto&g:gains)g.update(k);for(unsigned i=0;i<k;++i)for(unsigned c=0;c<2;++c)a[(start+i)*2+c]=gains[0].apply(dry[i*2+c],i)+gains[1].apply(a[(start+i)*2+c],i);}}
};
}

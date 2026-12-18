#pragma once
#include "spring_convolver.h"
#include "SpringPhase.h"
namespace reyfx {
// The shared Spring circuit owns four delay rings and a nonuniform IR engine.
// Native vector addresses and FFT handles never enter a saved source state.
struct SpringAmpState {
 SpringConvolver ir;
 SpringPhase phase;
 std::array<std::vector<float>,4> rings;
 std::array<uint32_t,44>coldAlgo{};
 std::vector<std::vector<uint32_t>>coldHeaders;
 float rate=0;
 void prepare(float r,const uint32_t*child){rate=r;phase = {};ir.prepare(r);coldAlgo=ir.algo;coldHeaders.clear();for(const auto&l:ir.levels)coldHeaders.push_back(l.w);for(unsigned i=0;i<4;++i)rings[i].assign(child[23+10*i],0.f);}
 void resetIR(){phase = {};ir.algo=coldAlgo;std::fill(ir.aggregate.begin(),ir.aggregate.end(),0.f);std::fill(ir.input.begin(),ir.input.end(),0.f);std::fill(ir.output.begin(),ir.output.end(),0.f);for(unsigned i=0;i<ir.levels.size();++i){auto&l=ir.levels[i];const auto part=l.kind?0u:l.w[29],offset=l.kind?0u:l.w[30];l.w=coldHeaders[i];if(!l.kind){l.w[29]=part;l.w[30]=offset;}std::fill(l.order.begin(),l.order.end(),0u);std::fill(l.input.begin(),l.input.end(),0.f);std::fill(l.work.begin(),l.work.end(),0.f);for(auto&f:l.future)std::fill(f.begin(),f.end(),0.f);}}
 void relink(uint32_t*child){for(unsigned i=0;i<4;++i){auto*p=rings[i].data();const uint64_t begin=reinterpret_cast<uint64_t>(p),end=begin+rings[i].size()*4;std::memcpy(child+14+10*i,&begin,8);std::memcpy(child+16+10*i,&end,8);std::memcpy(child+18+10*i,&end,8);}}
 auto snapshot()const{std::vector<uint32_t>a;for(const auto&r:rings){const auto p=a.size();a.resize(p+r.size());std::memcpy(a.data()+p,r.data(),r.size()*4);}const auto b=ir.snapshot();a.insert(a.end(),b.begin(),b.end());return a;}
 void restore(const std::vector<uint32_t>&a){size_t p=0;for(auto&r:rings){if(a.size()-std::min(a.size(),p)<r.size())throw std::invalid_argument("Spring ring state length");std::memcpy(r.data(),a.data()+p,r.size()*4);p+=r.size();for(float x:r)if(!std::isfinite(x))throw std::invalid_argument("Spring ring state finite");}ir.restore(std::vector<uint32_t>(a.begin()+p,a.end()),rate);}
};
inline thread_local SpringAmpState*springAmpActive=nullptr;
struct SpringAmpScope {SpringAmpState*previous;explicit SpringAmpScope(SpringAmpState&s):previous(springAmpActive){springAmpActive=&s;}~SpringAmpScope(){springAmpActive=previous;}};
}

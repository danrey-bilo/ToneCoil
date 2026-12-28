#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <type_traits>
#include <vector>
namespace reyfx {
struct NumericLink {unsigned source,offset,target,addend;};
struct NumericMask {unsigned source,word,mask;};
struct NumericMutableRootLink {unsigned offset,first,second,third=~0u;};
template<class L,class=void>struct NumericTailPadding {static unsigned count(unsigned){return 0;}};
template<class L>struct NumericTailPadding<L,std::void_t<decltype(L::tailPadding)>> {static unsigned count(unsigned i){return L::tailPadding[i];}};
// Source-owned numeric storage. Layout and coefficients are captured before input;
// executable arithmetic is separately reconstructed and independently qualified.
template<class L>class NumericStorage {
public:
 alignas(32)std::array<uint32_t,L::rootWords>w{};
 std::array<std::vector<uint32_t>,L::regionCount>regions;
 std::array<unsigned,L::regionCount>regionSizes=L::sizes;
 std::array<unsigned,L::mutableRootLinks.size()>mutableRootSelections{};
 uint64_t previousRootAddress=0;
 uint32_t*words(unsigned i){return i?regions[i].data():w.data();}
 const uint32_t*words(unsigned i)const{return i?regions[i].data():w.data();}
 int64_t address(){return reinterpret_cast<int64_t>(w.data());}
 unsigned mutableRootValue(const NumericMutableRootLink&l)const{uint64_t p=0;std::memcpy(&p,reinterpret_cast<const unsigned char*>(w.data())+l.offset,8);if(p==previousRootAddress+l.first)return l.first;if(p==previousRootAddress+l.second)return l.second;if(l.third!=~0u&&p==previousRootAddress+l.third)return l.third;throw std::invalid_argument("Mutable owned link identity");}
 void relink(){if(previousRootAddress)for(unsigned i=0;i<L::mutableRootLinks.size();++i)mutableRootSelections[i]=mutableRootValue(L::mutableRootLinks[i]);for(const auto&l:L::links){if(!regionSizes[l.source])continue;const auto p=regionSizes[l.target]?reinterpret_cast<uint64_t>(words(l.target))+l.addend:uint64_t(0);std::memcpy(reinterpret_cast<unsigned char*>(words(l.source))+l.offset,&p,8);}previousRootAddress=reinterpret_cast<uint64_t>(w.data());for(unsigned i=0;i<L::mutableRootLinks.size();++i){const auto p=previousRootAddress+mutableRootSelections[i];std::memcpy(reinterpret_cast<unsigned char*>(w.data())+L::mutableRootLinks[i].offset,&p,8);}}
 void allocate(){for(unsigned i=1;i<L::regionCount;++i)regions[i].assign(regionSizes[i],0);}
 void allocate(const std::array<unsigned,L::regionCount>&sizes){regionSizes=sizes;allocate();}
 void loadCanonical(const uint32_t* source)
 {
     unsigned position = 0;
     for (unsigned region = 0; region < L::regionCount; ++region)
     {
         if (L::scratch[region])
             continue;
         std::copy_n(source + position, regionSizes[region], words(region));
         position += regionSizes[region];
     }
     finishCanonicalLoad();
 }

 void finishCanonicalLoad()
 {
     for (unsigned i = 0; i < L::mutableRootLinks.size(); ++i)
     {
         const auto& link = L::mutableRootLinks[i];
         const auto value = w[link.offset / 4];
         if (w[link.offset / 4 + 1] || !value
             || (value - 1 != link.first && value - 1 != link.second
                 && (link.third == ~0u || value - 1 != link.third)))
             throw std::invalid_argument("Canonical owned link identity");
         mutableRootSelections[i] = value - 1;
     }
     previousRootAddress = 0;
     relink();
 }
 auto snapshot()const{std::vector<uint32_t>a;a.reserve(L::stateWords);for(unsigned ix=0;ix<L::regionCount;++ix){if(L::scratch[ix]||!regionSizes[ix])continue;std::vector<uint32_t>r(words(ix),words(ix)+regionSizes[ix]);for(const auto&l:L::links)if(l.source==ix){r[l.offset/4]=0;r[l.offset/4+1]=0;}for(const auto&m:L::masks)if(m.source==ix)r[m.word]&=m.mask;const auto tail=NumericTailPadding<L>::count(ix);if(tail>r.size())throw std::invalid_argument("Numeric padding extent");std::fill(r.end()-tail,r.end(),0u);if(ix==0){for(unsigned i:L::zero)r[i]=0;for(unsigned i:L::booleans)r[i]&=255;for(const auto&l:L::mutableRootLinks){r[l.offset/4]=mutableRootValue(l)+1;r[l.offset/4+1]=0;}}a.insert(a.end(),r.begin(),r.end());}return a;}
};
}

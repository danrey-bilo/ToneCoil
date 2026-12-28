#pragma once
#include "geometry.h"
#include <string>
#include <stdexcept>

namespace studio {
enum class Model {
    Vintage, Honey, Alloy, Ebony, Precision, Bronze, Crown, Rail, Paddle, Spear, Hearth, Jazz, JcDial,
    Jet, Dielectric, Ribbed, Speed, Ocean, Cream, Band, Inner, Radio, Skirted, Bar, CompactGrip, CompactLevel, CompactOD, CompactMT, CompactDist, DriverCap, OctaveBar, ShimmerKnob, PowerSpear, VhDial, MarkVKnob, MarkVSelector, TcKnob, CaliforniaKnob, TsDrive, TsLevel, TsTone, Lever, Mini, Cross, Foot, DriverFoot, OctaveVoice, OctaveBypass, OctaveUp, ShimmerMode, ShimmerBypass, Jack, Fader,
    Speaker, Weber8, Legend15, Silver12, Vintage30, British12, Heavy12, Shadow12, Alnico12, Ceramic12, GreenNW, GreenNE, GreenSW, GreenSE, FaneNW, FaneSE, FaneNE, FaneSW, Mesa30NW, Mesa30SE, Mesa30NE, Mesa30SW, Din5, Mains, Phillips, PvScrew, Rocker, Ruby, MarkToggle, MarkPower, TcPower, MarkFader, JvmPower, PvPower, V3Toggle, V3Power, V3Slide,
    HiToggle, HiInput, JetToggle, JetInput, PowerAmber, KeyMetal, KeyIvory, KeyMode, KeyGlass, PvKey, V3Socket, PowerKey
};
inline bool shimmerPlunger(Model model){
    return model==Model::ShimmerMode || model==Model::ShimmerBypass;
}
inline bool octavePlunger(Model model){
    return model==Model::OctaveBypass || model==Model::OctaveUp;
}
inline bool markLever(Model model) {
    return model==Model::MarkToggle || model==Model::MarkPower || model==Model::TcPower;
}
inline bool jetLever(Model model) {
    return model==Model::JetToggle || model==Model::JetInput;
}
inline bool hiLever(Model model) {
    return model==Model::HiToggle || model==Model::HiInput || jetLever(model);
}
inline Model modelByName(const std::string& id) {
    const std::string ids[]={"vintage","honey","alloy","ebony","precision","bronze","crown","rail","paddle","spear","hearth","jazz","jc-dial","jet","dielectric","ribbed","speed","ocean","cream","band","inner","radio","skirted","bar","compact-grip","compact-level","compact-od","compact-mt","compact-dist","driver-cap","octave-bar","shimmer-knob","power-spear","vh-dial","mv-dial","mv-selector","tc-knob","ctw-knob","ts-drive","ts-level","ts-tone","lever","mini","cross","foot","driver-foot","octave-voice","octave-bypass","octave-up","shimmer-mode","shimmer-bypass","jack","fader","speaker",
        "weber8","legend15","silver12","vintage30","british12","heavy12","shadow12","alnico12","ceramic12","green12-nw","green12-ne","green12-sw","green12-se","fane12-nw","fane12-se","fane12-ne","fane12-sw","mesa-v30-nw","mesa-v30-se","mesa-v30-ne","mesa-v30-sw","din5","mains","phillips","pv-screw","rocker","ruby","mark-toggle","mark-power","tc-power","mark-fader","jvm-power","pv-power","v3-toggle","v3-power","v3-slide","hi-toggle","hi-input","jet-toggle","jet-input","power-amber","key-metal","key-ivory","key-mode","key-glass","pv-key","v3-socket","power-key"};
    for (int i=0;i<int(std::size(ids));i++) if(id==ids[i]) return Model(i);
    throw std::invalid_argument("Unknown hardware model " + id);
}
using M=Material;
struct Ring { float r, z, depth=0; };
template<class Groove, class Transform>
inline void lathe(Scene& scene, Material m, const std::vector<Ring>& section, Groove groove,
                  Transform transform,int segments=384) {
    surface(scene,int(section.size()),segments,[&](int i,float t){
        auto [r,z,d]=section[i];
        float f=r-d*groove(t,z);
        return transform(V{f*sinf(t),f*cosf(t),z});
    },[m](int){return m;});
}
inline V unchanged(V p) { return p; }
inline float plain(float,float) { return 0; }
inline void turned(Scene& scene, Material m, const std::vector<Ring>& rings,int n=384){
    lathe(scene,m,rings,plain,unchanged,n);
}
inline float curve(float a,float b,float c,float d,float t) {
    return b+.5f*t*((c-a)+t*((2*a-5*b+4*c-d)+t*(3*(b-c)+d-a)));
}
inline float signedPower(float x,float p) { return std::copysign(std::pow(std::abs(x),p),x); }
inline void chickenHead(Scene& scene) {
    // Moulded skirt. A shallow crown blends into the two sides of the raised selector.
    turned(scene,M::Bakelite,{{0,1.8f},{80,1.8f},{84,2},{86,2.4f},{87.3f,3.8f},
        {88.25f,5.3f},{88.5f,7.2f},{88.5f,8.6f},{88.1f,9.3f},{87.8f,9.8f},
        {87.95f,10.6f},{87.84f,12.4f},{87.25f,14.4f},{86.2f,16.3f},
        {84.7f,18.05f},{82.5f,19.7f},{79.5f,21.7f},{75,24.3f},{70,26.8f},
        {65,29},{60,31},{54,32.95f},{47,34.8f},{39,36.4f},{33,37.4f},{26,38.3f},
        {18,39.1f},{9,39.8f},{0,40}});
    // Section through the wing from the squared heel to the tapered pointer.
    // y, half width, bottom, crown, cross-section exponent.
    static constexpr float sections[][5]={
        {-110.2f,0,45,45,.84f},{-110,9,38,53,.81f},{-109,16,30,61,.74f},
        {-107,20.1f,25,66,.66f},{-104.5f,22.9f,22,70,.57f},{-101,24.3f,20.5f,73.2f,.47f},
        {-96,25.1f,19.7f,76,.41f},{-88,26.2f,19,78.5f,.39f},{-77,27,17,81.1f,.4f},
        {-62,27.7f,15,84,.41f},{-44,27.8f,15,86.4f,.42f},{-27,27.3f,15,88.75f,.45f},
        {-9,26.3f,15,90.4f,.46f},{11,24.8f,15,91.7f,.49f},{31,23,15,91.8f,.52f},
        {50,20.9f,16,90.2f,.55f},{67,18.3f,17,87.6f,.57f},{81,15.9f,19,83.5f,.57f},
        {95,12.8f,22,77.3f,.6f},{106,9.8f,25,70,.62f},{115,6.65f,28.6f,62,.68f},
        {120,4.2f,32.3f,56,.82f},{122.5f,2.5f,35,51,.9f},{123.65f,0,42,42,1}
    };
    constexpr int n=int(std::size(sections));
    constexpr int slices=6;
    surface(scene,(n-1)*slices+1,256,[&](int row,float theta){
        const int i=std::min(n-2,row/slices);
        auto eval=[&](int k){
            return curve(sections[std::max(0,i-1)][k],sections[i][k],sections[i+1][k],
                         sections[std::min(n-1,i+2)][k],float(row-i*slices)/slices);
        };
        float y=eval(0), w=eval(1), bottom=eval(2), top=eval(3), e=eval(4);
        float a=signedPower(sinf(theta),e), b=signedPower(cosf(theta),e);
        float z=mix(bottom,top,b*.5f+.5f);
        // Draft at the base, and the slight crown left by the two-piece mould.
        float x=w*a*(1.01f-.16f*b);
        z-=sq(a)*1.8f*ramp(.3f,1.f,b);
        return V{x,y,z};
    },[](int){return M::Wing;},-1);
}

inline void skirt(Scene& scene,float lift,Material finish=M::Bakelite) {
    turned(scene,finish,{{0,2},{86,2},{90,2.2f},{92,3.4f},{92.6f,4.8f},{92.6f,6.2f},
        {92.3f,7.45f},{91.9f,8.1f},{91.1f,8.8f},{90.3f,9.23f},
        {89.6f,9.46f},{88.9f,9.58f},{85.8f,10.5f},{82.1f,11.9f},
        {78,13.8f},{75.5f,15.3f},{72.5f,17.4f},{71,18.4f},{68,20},{64,20+lift},{0,20+lift}});
}
inline void scallop(Scene& scene,Model model) {
    bool dark=model==Model::Ebony;
    bool warm=model==Model::Bronze;
    skirt(scene,1,dark?M::Fluted:M::Bakelite);
    int lobes=warm?10:(dark?16:14);
    float amount=warm?16.f:11.5f;
    auto mill=[=](float t,float){
        float u=.5f-.5f*cosf(lobes*t);
        return u*u*(1.25f-u*.25f);
    };
    lathe(scene,dark?M::Rubber:M::Fluted,{{0,20},{60,20},{77,20,amount},{78.3f,21,amount},
        {78.9f,23,amount},{78.65f,25,amount},{78,44,amount},{76.7f,87,amount},
        {76,92,amount},{75.45f,94.5f,amount-.4f},{74.5f,95.95f,amount-.8f},
        {73,97.3f,amount-1.6f},{71.1f,98.05f,amount-2.8f},{68.3f,98.6f,amount-4.9f},
        {65,99,amount-7.9f},{61,99.35f,std::max(0.f,amount-10.45f)},
        {57,99.8f,1.1f},{54.5f,100,0},{52,100.16f},{51.2f,99.93f},
        {50.7f,99.15f},{50.25f,97.75f},{50,96.2f},{48,96},{0,96}},mill,unchanged,lobes*56);
    if(dark) {
        turned(scene,M::Carbon,{{0,96},{47,96},{48.7f,96.7f},{49.1f,98.8f},{48.8f,99.85f},
            {48.3f,100.3f},{47.2f,100.8f},{46.5f,101},{42.5f,101.4f},{40,101.5f},
            {39,101.35f},{38.6f,101.02f},{38.1f,101.25f},{37.7f,101.67f},
            {32,102.2f},{24,102.78f},{14,103.21f},{0,103.5f}});
    } else {
        turned(scene,warm?M::Brass:M::Silver,{{0,96.2f},{47,96.2f},{48.4f,96.7f},{48.95f,97.7f},
            {48.95f,99.45f},{48.67f,100.1f},{47.64f,101.1f},{46.9f,101.37f},
            {46.3f,101.4f},{44.7f,101.46f},{38,101.38f},{30,101.3f},
            {20,101.17f},{8,101.08f},{0,101}});
    }
}
inline void knurled(Scene& scene,Model model) {
    bool gold=model==Model::Honey;
    float height=gold?110.f:101.f;
    float r=gold?87.5f:86.25f;
    int lobes=gold?48:64;
    float depth=gold?6.6f:4.7f;
    auto mill=[=](float t,float){
        float u=.5f-.5f*cosf(lobes*t);
        return smooth(u);
    };
    turned(scene,gold?M::Bakelite:M::Steel,{{0,1.3f},{88,1.3f},{91,2},{92.5f,4},{92.65f,6},
        {92,7.75f},{90.5f,8.5f},{88,9.2f},{83,10.5f},{79,11},{0,11}});
    lathe(scene,gold?M::Fluted:M::Gunmetal,{{0,10.8f},{74,10.8f},{r,11,depth},
        {r+.8f,14,depth},{r,50,depth},{r-.5f,height-9,depth},{r-.8f,height-6,depth},
        {r-1.4f,height-4.25f,depth-.5f},{r-2.5f,height-3.1f,depth-1.3f},
        {r-4.1f,height-2.53f,depth-2.5f},{r-6,height-2.25f,1.05f},
        {r-8,height-2},{r-11,height-1.97f},{r-13,height-2.1f},{r-14.4f,height-3.3f},
        {r-15,height-5},{0,height-5}},mill,unchanged,lobes*20);
    if(gold) {
        turned(scene,M::Amber,{{0,105},{68,105},{70.2f,105.6f},{70.5f,106.9f},
            {70.45f,108.9f},{69.9f,110.3f},{68.7f,111.7f},{67.8f,112.3f},{66.5f,112.83f},
            {64.55f,113.1f},{63.4f,113.02f},{62.9f,112.5f},{62.3f,112.4f},{61.8f,112.97f},
            {61.2f,113.33f},{58,113.6f},{51,114.2f},{46,114.65f},{37,115.34f},
            {28,115.76f},{20,116.04f},{12,116.25f},{0,116.37f}});
    } else {
        turned(scene,M::Steel,{{0,96},{69,96},{70.7f,96.6f},{71.25f,98.2f},{71,99.6f},
            {69.5f,101},{67.5f,102.5f},{66.5f,102.55f},{65.5f,102.4f},
            {64.5f,100.8f},{63,100},{0,100}});
        turned(scene,M::Gunmetal,{{0,100},{61.6f,100},{63.4f,100.8f},{64,102},{63.8f,103.1f},
            {62.9f,103.8f},{61,104.1f},{56,104.2f},{51,104.4f},
            {40,104.7f},{30,104.92f},{15,105.1f},{0,105.25f}});
    }
}
} // namespace studio
#include "knobs.h"
#include "jet-dial.h"
#include "jc-dial.h"
#include "power-spear.h"
#include "vh-dial.h"
#include "mark-v.h"
#include "triple-crown.h"
#include "california.h"
#include "ts9.h"
#include "power-amber.h"
#include "power-key.h"
#include "fittings.h"
#include "driver.h"
#include "octave.h"
#include "shimmer.h"
#include "jvm.h"
#include "peavey.h"
#include "v3m.h"
#include "hiwatt.h"
#include "connectors.h"
#include "speaker.h"
#include "greenback.h"
#include "fane.h"
#include "mesa-v30.h"
namespace studio {
inline void makeModel(Scene& scene,Model model,float pose=0) {
    switch(model) {
        case Model::Band: case Model::Inner: case Model::CompactMT: case Model::CompactDist: eqKnob(scene,model); break;
        case Model::CompactGrip: case Model::CompactOD: case Model::CompactLevel: compactDial(scene,model==Model::CompactLevel); break;
        case Model::Vintage: chickenHead(scene); break;
        case Model::CaliforniaKnob: california::dial(scene); break;
        case Model::TsDrive: case Model::TsLevel: case Model::TsTone:
            ts9::knob(scene,model); break;
        case Model::Alloy: case Model::Ebony: case Model::Bronze: scallop(scene,model); break;
        case Model::Honey: case Model::Precision: knurled(scene,model); break;
        case Model::Mini: case Model::Lever: flipSwitch(scene,model==Model::Mini,pose); break;
        case Model::TcPower: markToggle(scene,pose,true,true); break;
        case Model::MarkToggle: case Model::MarkPower:
            markToggle(scene,pose,model==Model::MarkPower); break;
        case Model::MarkFader: markFader(scene); break;
        case Model::Cross: flipSwitch(scene,true,pose,true); break;
        case Model::Rocker: case Model::Ruby: rocker(scene,model==Model::Ruby,pose); break;
        case Model::KeyMetal: case Model::KeyIvory: case Model::KeyMode: case Model::KeyGlass:
            pushKey(scene,model,pose); break;
        case Model::Crown: jvmDial(scene); break;
        case Model::Jet: jet::dial(scene); break;
        case Model::JcDial: jc120::dial(scene); break;
        case Model::PowerSpear: powerball::dial(scene); break;
        case Model::VhDial: vh4::dial(scene); break;
        case Model::TcKnob: tripleCrown::dial(scene); break;
        case Model::MarkVKnob: markFive::dial(scene,false); break;
        case Model::MarkVSelector: markFive::dial(scene,true); break;
        case Model::PowerAmber: powerball::rocker(scene,pose); break;
        case Model::PowerKey: powerball::push(scene,pose); break;
        case Model::Rail: pv::pointer(scene); break;
        case Model::Bar: v3m::bar(scene); break;
        case Model::V3Toggle: v3m::toggle(scene,pose); break;
        case Model::HiToggle: case Model::HiInput: hiwatt::toggle(scene,pose,model==Model::HiInput); break;
        case Model::JetToggle: case Model::JetInput: hiwatt::toggle(scene,pose,model==Model::JetInput,true); break;
        case Model::V3Power: v3m::mains(scene,pose); break;
        case Model::V3Slide: v3m::ribbed(scene); break;
        case Model::PvPower: pv::mains(scene,pose); break;
        case Model::PvKey: pv::channelKey(scene,pose); break;
        case Model::JvmPower: jvmPower(scene,pose); break;
        case Model::ShimmerKnob: shimmerKnob(scene); break;
        case Model::ShimmerMode: case Model::ShimmerBypass:
            shimmerFoot(scene,pose,model==Model::ShimmerBypass); break;
        case Model::OctaveBar: octaveBar(scene); break;
        case Model::OctaveVoice: octaveVoice(scene,pose); break;
        case Model::OctaveBypass: case Model::OctaveUp:
            octaveFoot(scene,pose,model==Model::OctaveUp); break;
        case Model::DriverCap: driverCap(scene); break;
        case Model::DriverFoot: driverFoot(scene,pose); break;
        case Model::Foot: footSwitch(scene,pose); break;
        case Model::Jack: socket(scene); break;
        case Model::V3Socket: socket(scene,.044f+pose*.919f,int(pose*8+.5f)); break;
        case Model::Din5: pedalPort(scene); break;
        case Model::Mains: mainsEntry(scene); break;
        case Model::Phillips: case Model::PvScrew: panHead(scene,pose); break;
        case Model::Fader: sliderCap(scene); break;
        case Model::GreenNW: case Model::GreenNE: case Model::GreenSW: case Model::GreenSE:
            green::build(scene,model); break;
        case Model::FaneNW: case Model::FaneNE: case Model::FaneSW: case Model::FaneSE:
            fane::build(scene,model); break;
        case Model::Mesa30NW: case Model::Mesa30SE: case Model::Mesa30NE: case Model::Mesa30SW:
            mesa30::build(scene,model); break;
        case Model::Speaker: case Model::Weber8: case Model::Legend15: case Model::Silver12:
        case Model::Vintage30: case Model::British12: case Model::Heavy12: case Model::Shadow12: case Model::Alnico12: case Model::Ceramic12:
            speaker(scene,model); break;
        default: studioDial(scene,model); break;
    }
    scene.finish();
}
} // namespace studio

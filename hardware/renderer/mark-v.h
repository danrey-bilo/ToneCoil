#pragma once

// The mould of a single-slotted phenolic knob forms eight shallow scallops.
// The plain rear selector has a diamond grip with a separate round witness.
namespace studio::markFive {
constexpr float tilt=.157f;
inline void dial(Scene& scene,bool selector) {
    if(selector) {
        turned(scene,M::Bakelite,{{0,3},{66,3},{72,5},{74,9},{74,19},{0,19}});
        const auto ridge=[](float angle,float z) {
            const float grooves=48.f*angle;
            return .25f*(2+std::cos(grooves+z*.55f)+std::cos(grooves-z*.55f));
        };
        std::vector<Ring> profile={{0,12},{81,12},{86,14},{88,16}};
        for(int i=0;i<101;++i) {
            const float z=17+i*1.1f;
            profile.push_back({88.5f,z,3.8f*ramp(18,23,z)*ramp(128,123,z)});
        }
        profile.insert(profile.end(),{{88.3f,128},{87.5f,130},{86,131.7f},{83,134.5f},
            {79,137.6f},{76,139.5f},{73,140.8f},{68,141.28f},{40,141.8f},{0,141.9f}});
        lathe(scene,M::Enamel,profile,ridge,unchanged,48*9);
        return;
    }
    turned(scene,M::Bakelite,{{0,2.1f},{75,2.1f},{86,2.43f},{89,3.18f},{91.3f,5.6f},
        {92.41f,9.3f},{92.6f,12},{92.11f,15.4f},{91.35f,19.1f},{89.5f,24.3f},
        {86.6f,30.6f},{82.7f,36.3f},{78.7f,41.1f},{75.5f,44.1f},{72.5f,45.9f},
        {67,46.94f},{51.2f,47},{0,47}});
    const auto scallop=[](float angle,float) {
        const float u=std::abs(std::remainder(angle,tau/8));
        const float a=std::max(0.f,1.f-std::pow((tau/16-u)/.323f,2.f));
        return a*a*(1.97f-.97f*a);
    };
    lathe(scene,M::Enamel,{{0,33},{52,33},{66,34,4},{71,38,7.5f},{73.7f,43,9},
        {74.16f,51,9.7f},{74.01f,95,9.86f},{73.7f,114,10},{73.11f,124,10},
        {72.2f,129,9.61f},{70.7f,132.14f,8.74f},{68.45f,135.02f,7},
        {65.7f,137.02f,5.2f},{62.14f,138.16f,3.12f},{58.2f,138.84f,1.51f},
        {53,139.45f,.69f},{49,139.73f},{40,140.11f},{22,140.45f},{0,140.63f}},
        scallop,unchanged,8*84);
}

// A tall white card on each side and a broad charcoal floor. Using the
// normal at each point makes the highlight bend around the moulded grip.
inline V reflection(V sky,V dir,V p) {
    const float top=ramp(.57f,.96f,dir.z);
    const float x=dir.x+.048f*dir.y;
    const float y=dir.y+.08f*dir.x;
    const float panelY=-y-.00085f*p.y;
    const float plane=1.01f*ramp(-.192f,-.132f,x)*ramp(.094f,.073f,x)
        *ramp(-.195f,-.162f,panelY)*ramp(.042f,-.05f,panelY);
    const float rightCard=lobef((x-.061f)/.031f)*ramp(.01f,.07f,y)*ramp(.321f,.273f,y);
    const float leftCard=lobef((x+.073f)/.039f)*lobef((y-.214f)/.052f);
    const float right=lobef((x-.169f)/.042f)*ramp(.32f,.187f,y)*ramp(-.27f,-.11f,y);
    const float soft=lobef((x+.187f)/.074f)*lobef((y-.303f)/.135f);
    const float strip=lobef((x+.26f)/.058f)*lobef((y-.34f)/.074f);
    const float edge=lobef((dir.y-.41f)/.11f)*lobef((dir.x+.78f)/.175f)*ramp(3,28,p.z);
    return sky*.82f+V{.94f,.969f,1.02f}*((plane+2.55f*rightCard+10.22f*leftCard+2.01f*right+2.83f*soft+4.75f*strip)*top+edge*1.51f);
}
} // namespace studio::markFive

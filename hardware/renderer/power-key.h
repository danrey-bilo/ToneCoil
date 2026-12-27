#pragma once

namespace studio::powerball {
// Round, unmarked cream plunger. Keep the 212-unit collar and the travel
// of the common round key. The rolled edge continues into a convex face.
inline void push(Scene& scene,float pose){
    const float h=61.f-49.5f*pose;
    const float radius=106.f*(1-.127f*pose);
    std::vector<Ring> section{
        {0,.53f},{radius-3,.53f},{radius-1.1f,.77f},{radius,1.35f},
        {radius,h-9.08f},{radius-.36f,h-6.64f},{radius-1.13f,h-4.39f},
        {radius-2.27f,h-2.48f},{radius-3.99f,h-.83f},
        {radius-6.18f,h+.33f},{radius-8.51f,h+.92f}
    };
    for(int i=38;i>=0;--i){
        const float u=float(i)/39;
        section.push_back({(radius-8.51f)*u,h+.92f+5.88f*(1-sq(u))});
    }
    turned(scene,M::Ivory,section,224);
}

inline V plastic(V p,V n){
    // At the latch, the upper edge of the fixed bore shades the cap.
    // The base of the well still receives light reflected off the plate.
    const float recess=ramp(60,14,p.z);
    const float blocked=ramp(68,118,std::hypot(p.x-21,p.y+31));
    const float face=ramp(.12f,.89f,n.z);
    const float light=(1-.36f*recess)*(1-.59f*blocked*recess);
    const float edge=lobef((p.y+86.f)/15.f)*lobef(p.x/74.f);
    return V{.895f,.812f,.628f}*(light*mix(.58f,1.f,face))+
        V{.112f,.091f,.059f}*(edge*(.47f+.53f*recess));
}

inline V bounce(V incident,V dir,V n,V pos){
    const float stripe=lobef((dir.x+.14f)/.077f)*lobef((dir.y-.306f)/.049f);
    const float silk=lobef((dir.x+.103f)/.148f)*lobef((dir.y-.255f)/.113f);
    const float glint=(13.1f*stripe+1.23f*silk)*ramp(.65f,.91f,dir.z);
    const float underside=ramp(-.48f,-.89f,n.y);
    const float rim=lobef((dir.y+.71f)/.166f)*lobef((dir.x-.26f)/.48f);
    const float plate=.81f*rim+.17f*underside*ramp(5.f,34.f,pos.z);
    return incident*.38f+V{1.f,.985f,.918f}*(glint+plate);
}
} // namespace studio::powerball

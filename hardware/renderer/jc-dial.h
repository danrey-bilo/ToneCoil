#pragma once

namespace studio::jc120 {
// Roland JC-120 front-panel gallery. The silver cap is about 36 px
// across a 64 px skirt. A fixed scale surrounds the black moulding.
constexpr float tilt=.073f, pivot=125.f;
inline void dial(Scene& scene){
    turned(scene,M::Mould,{
        {0,2.1f},{88,2.1f},{90.6f,2.28f},{91.79f,2.98f},{92.26f,3.98f},
        {92.32f,6.32f},{92.09f,7.53f},{91.6f,8.48f},{90.88f,9.28f},
        {89.6f,10.22f},{86,12.41f},{82,14.53f},{78,16.54f},{74,18.3f},
        {70,19.93f},{66,21.38f},{62,22.58f},{56,23.64f},{0,24.21f}});
    // Narrow longitudinal teeth with a flat web between them. The rounded
    // upper ends stop below the smooth rolled lip of the aluminium seat.
    constexpr int flutes=20;
    auto mill=[](float t,float){
        const float u=std::abs(std::remainder(t,tau/flutes))*flutes/tau;
        return ramp(.079f,.306f,u);
    };
    lathe(scene,M::Enamel,{
        {0,15},{60,15},{70.75f,17.1f,8.4f},{71.3f,20.5f,8.9f},
        {71.45f,24.4f,9.12f},{71.19f,34,9.15f},{70.12f,70,9.19f},
        {68.81f,108,9.09f},{68.62f,112,9.02f},{68.26f,114,8.7f},
        {67.7f,115.34f,8.18f},{66.91f,116.25f,7.48f},{65.86f,117.16f,6.47f},
        {64,118.18f,4.76f},{61.44f,119.35f,2.41f},{59.51f,120.4f,.63f},
        {58.53f,121.22f},{57.41f,122.04f},{56.32f,122.48f},
        {55,122.57f},{54,122.43f},{53.38f,121.96f},{53.05f,121.17f},
        {52.82f,119.8f},{52.67f,118.44f},{0,118.44f}},mill,unchanged,flutes*40);
    turned(scene,M::Silver,{
        {0,118.5f},{51.15f,118.5f},{51.93f,119.22f},{52.02f,121.8f},
        {51.97f,122.42f},{51.78f,122.99f},{51.31f,123.51f},{50.73f,123.93f},
        {50.12f,124.15f},{49.34f,124.23f},{48.72f,124.26f},
        {39.4f,124.51f},{28,124.74f},{15,124.91f},{7,124.98f},{0,125}});
}

inline V aluminium(V spoke,V pos){
    // The turns in the spun disc see two long horizontal reflections,
    // with broad cool fill between them. Directions remain in room space.
    const float h=.061f*spoke.x+.998f*spoke.y;
    const float band=lobef(h/.536f);
    const float ring=lobef((std::abs(h)-.488f)/.132f);
    const float core=ramp(2,12,radius(pos));
    const float spread=.366f+.029f*spoke.y+.039f*spoke.x+.042f*pos.y/52.f;
    return V{.959f,.976f,1.067f}*mix(.57f,spread+.74f*band+.139f*ring,core);
}
inline V plastic(V incident,V dir,V n,V pos){
    // A broad low reflection on the sloping skirt, two smaller cards
    // on the crests and blue-grey light from the recessed faceplate.
    const float skirt=ramp(27,18,pos.z);
    const float side=ramp(0,-.69f,dir.z);
    const float window=lobef((dir.x+.62f)/.25f)*lobef((dir.y-.58f)/.24f);
    const float strip=lobef((dir.y-.61f+.23f*dir.x)/.096f)*lobef((dir.x-.52f)/.256f);
    const float panel=lobef((dir.x+.123f)/.11f)+.67f*lobef((dir.x-.124f)/.066f);
    const float lip=lobef((n.x+.282f)/.184f)*lobef((n.y-.147f)/.19f);
    const float lower=ramp(-10,-49,pos.y)*lobef((n.z-.58f)/.41f);
    return incident*(.739f-.564f*skirt-.12f*side)
        +V{.83f,.902f,1.04f}*(skirt*(1.72f*window+1.39f*strip)+1.85f*lip
            +side*(.015f+.096f*panel)*ramp(16,54,pos.z)+.32f*lower);
}
} // namespace studio::jc120

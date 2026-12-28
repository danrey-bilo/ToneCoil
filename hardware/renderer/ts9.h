#pragma once

// TS9. All three inserts are at the same height above the casting.
// Express each diameter in a common atlas cell and keep the spindle fixed.
namespace studio::ts9 {
inline bool dial(Model m) {
    return m==Model::TsDrive || m==Model::TsLevel || m==Model::TsTone;
}
inline float scale(Model m) { return 88.f/(m==Model::TsTone?7.376f:8.696f); }
inline float tilt(Model m) { return m==Model::TsTone?.0448f:.06856f; }
inline float offset(Model m) {
    return m==Model::TsDrive?-.03423f:m==Model::TsLevel?.03423f:0.f;
}

inline void knob(Scene& scene,Model m) {
    const bool small=m==Model::TsTone;
    const float units=scale(m);
    const float cap=small?5.18f:6.27f;
    const float r=88.f/units;
    const float top=r*.896f;
    const float teeth=small?80.f:92.f;
    auto mm=[units](V p){return p*units;};
    auto flute=[teeth](float t,float){
        const float u=.5f+.5f*cosf(teeth*t);
        return u*u*(1.72f-.72f*u);
    };

    // The thin mould seam, taper and rolled rim catch three different lights.
    lathe(scene,M::Mould,{
        {0,2.44f},{r-.49f,2.44f},{r-.17f,2.49f},{r-.05f,2.61f},
        {r,2.73f},{r,3.11f},{r-.041f,3.15f},{r-.044f,3.26f},
        {r-.015f,3.32f},{r-.106f,4.76f},{r*.953f,8.52f},
        {r*.933f,10.89f},{r*.927f,11.38f},{r*.918f,11.53f},
        {top+.08f,11.59f},{top-.32f,11.63f},{0,11.63f}
    },plain,mm,512);
    lathe(scene,M::Fluted,{
        {0,11.24f},{top-.27f,11.24f},{top-.16f,11.59f,.087f},
        {top-.04f,11.66f,.158f},{top,11.78f,.21f},
        {top,15.11f,.204f},{top-.025f,15.34f,.158f},
        {top-.082f,15.52f,.074f},{top-.195f,15.68f,.019f},
        {top-.349f,15.768f},{top-.516f,15.802f},
        {cap+.344f,15.823f},{cap+.209f,15.808f},
        {cap+.115f,15.772f},{cap+.067f,15.68f},
        {cap+.039f,15.544f},{cap-.17f,15.481f},{0,15.481f}
    },flute,mm,int(teeth)*14);
    lathe(scene,M::Silver,{
        {0,15.484f},{cap-.05f,15.484f},{cap,15.627f},
        {cap,15.762f},{cap-.029f,15.826f},{cap-.126f,15.907f},
        {cap-.178f,15.935f},{cap-.216f,15.947f},
        {cap-.265f,15.94f},{cap-.29f,15.928f},{cap-.33f,15.944f},
        {cap-.394f,15.959f},{cap-.468f,15.964f},{cap*.62f,15.971f},{0,15.975f}
    },plain,mm,640);
}

// Diffusion cards in the studio stay put. Only the turning marks and the
// printed line rotate. Left and right inserts see slightly different cards.
inline V insert(V spoke,V p,float field) {
    float x=spoke.x, y=spoke.y;
    float arc=x*(.38f+field)+y*.926f;
    float wedge=lobef((std::abs(arc)-.956f)/.256f);
    float dark=lobef((arc+.034f)/.367f);
    float rim=lobef((arc+.492f)/.082f)+.52f*lobef((arc-.644f)/.049f);
    float warm=lobef((x-.832f)/.29f)*ramp(.12f,-.71f,y);
    float glint=lobef((x+.312f-field)/.134f)*ramp(.64f,.96f,y);
    float intensity=.471f+.331f*wedge-.224f*dark+.082f*rim+.462f*glint;
    V refl=V{1.f,.986f,.962f}*(intensity*(.963f+p.y*.00146f-p.x*.00054f));
    return refl+V{.116f,.102f,.086f}*warm;
}
} // namespace studio::ts9

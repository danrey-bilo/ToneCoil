#pragma once
// Hylight SE4123, rear-loaded Fane 122231. The front-view proportions
// come from the 1974 Pulsonic 6441 cone. Axial depth and bead sections are
// estimated. The normalised 320-unit carrier fits the 309 mm frame.
namespace studio::fane {
constexpr float cap=37.95f, pitch=153.6f;
inline bool exists(Model m){return m>=Model::FaneNW&&m<=Model::FaneSW;}
inline V stock(Model m){
    switch(m){
        case Model::FaneNW:return {43.9f,-97.2f,0};
        case Model::FaneNE:return {-118.73f,72.1f,0};
        case Model::FaneSW:return {174.4f,107.86f,0};
        default:return {-78.4f,-112.2f,0};
    }
}
inline float cone(float r){
    return 3.2f+58.34f*powf(r/122.6f,1.34f);
}
inline void build(Scene& scene,Model model){
    const V sheet=stock(model);
    // Seen from the front, each basket's solder lugs point inward. The
    // cones stay concentric, independent of the clocking of the insulated pair.
    const float clock=rad*((model==Model::FaneNW)?135.f:(model==Model::FaneNE)?225.f:
                           (model==Model::FaneSW)?45.f:-45.f);
    const auto organic=[&](V p){
        const V t=p+sheet;
        return V{p.x,p.y,p.z+.075f*sinf(.117f*t.x)*cosf(.218f*t.y)+.035f*cosf(.41f*t.x+.19f*t.y)};
    };
    turned(scene,M::Frame,{{0,1},{126,1},{134,52},{143,60.9f},{157,61.1f},
        {159.7f,61.32f},{160,61.63f},{160,63.4f},{159.75f,63.98f},{159.21f,64.22f},
        {158.64f,64.29f},{146,64.12f},{134,62.12f},{127,5},{0,5}},640);
    // Compressed black gasket and the recess for the four fixing holes.
    // The plywood aperture normally hides both these parts.
    lathe(scene,M::Felt,{{145,63},{158.72f,63},{158.9f,69.9f},{158.57f,70.75f},
        {158.03f,71.03f},{146.78f,71.1f},{146.23f,70.82f},{145.97f,70.43f},
        {145.75f,64.37f},{145,63}},plain,[&](V p){
            const float dx=std::abs(std::remainder(atan2f(p.x,p.y)-tau/8,tau/4))*pitch;
            const float scale=1.f-8.8f*(1.f-ramp(1.7f,4.6f,dx))*ramp(146.f,158.f,radius(p))/radius(p);
            return organic({p.x*scale,p.y*scale,p.z});
        },2048);
    for(int i=0;i<4;i++){
        const float a=tau*(i+.5f)*.25f;
        const V axis{pitch*sinf(a),pitch*cosf(a),64.32f};
        lathe(scene,M::Slot,{{0,0},{3.6f,0},{3.6f,.06f},{3.44f,.14f},{0,.16f}},
              plain,[&](V p){return p+axis;},64);
    }
    // Eight shallow annular ribs pressed in the paper. Do not copy the
    // approximately 1:6 dustcap from a Greenback onto this cone.
    std::vector<Ring> paper;
    for(int i=0;i<=320;i++){
        const float r=122.24f-i*.29f;
        float z=cone(r);
        for(int j=0;j<8;j++){
            const float d=r-(71.1f+j*5.7f);
            z+=(.598f+.026f*j)*lobef(d/1.53f)-.316f*lobef((d+2.44f)/1.69f);
        }
        paper.push_back({r,z});
    }
    paper.push_back({0,cone(0)});
    lathe(scene,M::Paper,paper,plain,organic,512);
    // Two rounded fabric rolls with a narrow, lacquered valley between them.
    std::vector<Ring> rim{{118,52},{146.7f,52},{146.72f,64.4f},{146.5f,64.78f},
        {145.48f,64.84f},{141.9f,64.8f},{141.47f,64.39f},{141.1f,63.48f}};
    for(int i=0;i<=72;i++){
        const float t=i/72.f;
        const float roll=1.f-cosf(2.f*tau*t);
        rim.push_back({140.8f-17.5f*t,63.21f-1.42f*t+roll*(1.55f+.51f*t)});
    }
    rim.push_back({122.3f,61.52f});
    rim.push_back({120.2f,60.11f});
    rim.push_back({118.1f,58.55f});
    lathe(scene,M::Surround,rim,plain,organic,640);
    const float z=cone(cap);
    // Shallow charcoal fibre dome with an irregular adhesive fillet.
    std::vector<Ring> cover{{0,3.8f},{cap-3,z-3},{cap+.22f,z+.26f},
        {cap-.37f,z+.95f},{cap-1.04f,z+1.12f},{cap-2.09f,z+.79f},{cap-2.76f,z+.81f}};
    for(int i=0;i<=62;i++){
        const float t=1-i/62.f;
        cover.push_back({(cap-2.99f)*t,z+.84f+12.88f*(1.f-t*t)});
    }
    lathe(scene,M::DustCap,cover,plain,[&](V p){
        const float r=radius(p);
        if(r>34.f){
            const float delta=.17f*sinf(.51f*(p.x+sheet.x))*sinf(.57f*(p.y+sheet.y))
                +.16f*sinf(p.x*1.77f+p.y*1.997f);
            const float scale=1.f+delta*ramp(34,37.74f,r)/r;
            p.x*=scale;p.y*=scale;
        }
        return organic(p);
    },512);
    for(float side:{-1.f,1.f}){
        surface(scene,43,32,[&](int i,float theta){
            const float u=i/42.f;
            const float t=clock+side*(.56f+.023f*sinf(u*6.f+.057f*sheet.y))+.018f*sinf(sheet.x);
            const float r=36.55f+13.8f*u;
            const float w=.78f+2.28f*ramp(.21f,.54f,u);
            const float a=w*ramp(0,.134f,u)*ramp(1,.82f,u)*(.94f+.069f*cosf(28.f*u+sheet.x));
            const float along=a*sinf(theta);
            return organic({r*sinf(t)+along*cosf(t),r*cosf(t)-along*sinf(t),
                            cone(r)+.14f+(.32f+.235f*a)*cosf(theta)});
        },[](int){return M::Bakelite;});
    }
}
} // namespace studio::fane

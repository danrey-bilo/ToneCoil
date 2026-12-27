#pragma once
// MESA UK Vintage 30, rear mount. Basket and drill diameters are from
// MESA part 763530. The front photograph spans 433 px across the steel frame,
// 84 px across the dust cover. Axial dimensions and baffle pitch are estimates.
namespace studio::mesa30 {
constexpr float mm=320.f/309.f;
constexpr float pitch=297.f*.5f*mm, hole=7.9f*.5f*mm;
constexpr float cap=31.05f, gasket=71.4f, incline=12.f*rad;
constexpr V pivot{0,0,gasket+18.f*mm}, origin{0,0,124};
inline bool exists(Model m){return m>=Model::Mesa30NW&&m<=Model::Mesa30SW;}
inline bool upper(Model m){return m==Model::Mesa30NW||m==Model::Mesa30NE;}
inline V stock(Model m){
    switch(m){
        case Model::Mesa30NW:return {132.71f,-88.15f,0};
        case Model::Mesa30NE:return {-47.87f,158.53f,0};
        case Model::Mesa30SW:return {58.21f,116.67f,0};
        default:return {-116.6f,-74.45f,0};
    }
}
inline float cone(float r){
    return 3.6f+57.7f*powf(r/119.f,1.35f);
}
inline void build(Scene& scene,Model model){
    const V sheet=stock(model);
    // Pivot at the front of the plywood. Pitch moves the gasket and the
    // recessed dust cap through different distances in the camera plane.
    const auto pose=[=](V p){return upper(model)?(p-pivot).pitch(incline)+origin:p;};
    const auto pulp=[=](V p){
        const V t=p+sheet;
        p.z+=.072f*sinf(.19f*t.x)*cosf(.27f*t.y)+.034f*cosf(.38f*t.x+.19f*t.y);
        return pose(p);
    };
    lathe(scene,M::Frame,{{0,1},{126,1},{135,52},{143,60.9f},{158.74f,61.3f},
        {159.7f,61.54f},{160,62.12f},{160,63.4f},{159.75f,64.12f},{159,64.3f},
        {146,64.06f},{143,60.9f},{134,58.16f},{126,5},{0,5}},plain,pose,640);
    // Four gasket segments with the slots cut into the outside edge.
    lathe(scene,M::Felt,{{146,63},{158.75f,63},{159,65},{159,70.54f},
        {158.63f,71.12f},{158.2f,gasket},{146.94f,gasket},{146.31f,71.03f},
        {146.07f,70.23f},{145.97f,64.23f},{146,63}},plain,[&](V p){
            const float dx=std::abs(std::remainder(atan2f(p.x,p.y)-tau/8,tau/4))*pitch;
            const float r=radius(p);
            const float notch=(1-ramp(hole-.45f,hole+1.32f,dx))*ramp(146.f,158.f,r);
            const float k=1.f-10.23f*notch/r;
            return pulp({p.x*k,p.y*k,p.z});
        },2048);
    for(int i=0;i<4;i++){
        const float t=tau*(i+.5f)*.25f;
        const V axis{pitch*sinf(t),pitch*cosf(t),64.26f};
        lathe(scene,M::Slot,{{0,0},{hole,0},{hole,.16f},{0,.16f}},
              plain,[&](V p){return pose(p+axis);},64);
    }
    // Measured ridge radii in the catalogue view are 98, 106, 113, 120,
    // 128, 136, 144 and 152 px. The pulp softens towards the voice coil.
    std::vector<Ring> paper;
    for(int i=0;i<=320;i++){
        const float r=120.6f-.295f*i;
        float z=cone(r);
        for(int j=0;j<8;j++){
            const float d=r-(72.43f+5.43f*j+.035f*j*j);
            z+=(.57f+.033f*j)*lobef(d/1.49f)-.36f*lobef((d+2.18f)/1.44f);
        }
        paper.push_back({r,z});
    }
    paper.push_back({0,cone(0)});
    lathe(scene,M::Paper,paper,plain,pulp,512);
    // Doped paper bellows. Carry the varnish behind the gasket, then
    // intersect the conical sheet just outside the last pressed ridge.
    std::vector<Ring> rim{{116,51},{146.8f,52},{146.85f,64.74f},{146.39f,65.1f},
        {145.47f,65.16f},{143.19f,64.87f},{142.2f,64.03f},{141.9f,63.18f}};
    for(int i=0;i<=108;i++){
        const float t=i/108.f;
        const float z=(1.f-cosf(3.f*tau*t))*(1.41f+.43f*t);
        rim.push_back({141.78f-20.12f*t,63.11f+z-1.19f*t});
    }
    rim.push_back({120.1f,62.08f});
    rim.push_back({118.8f,61.14f});
    rim.push_back({116,58.7f});
    lathe(scene,M::Surround,rim,plain,pulp,640);
    const float z=cone(cap);
    std::vector<Ring> dome{{0,3.8f},{cap-3,z-3},{cap+.4f,z+.26f},{cap-.17f,z+1.02f},
        {cap-.67f,z+1.16f},{cap-1.55f,z+.85f},{cap-2.27f,z+1.13f}};
    for(int i=0;i<=60;i++){
        const float t=1-i/60.f;
        dome.push_back({(cap-2.45f)*t,z+1.34f+10.74f*(1.f-t*t)});
    }
    lathe(scene,M::DustCap,dome,plain,[&](V p){
        const float r=radius(p);
        if(r>27.f){
            const V uv=p+sheet;
            const float bead=.17f*sinf(1.37f*uv.x+.28f*uv.y)+.23f*cosf(.42f*uv.y-.16f*uv.x);
            const float k=1.f+bead*ramp(27.f,31.f,r)/r;
            p.x*=k;p.y*=k;
        }
        return pulp(p);
    },512);
    // Inward-facing terminals as seen through the open rear of a Recto.
    // Each lead-out has a narrow stem and a slightly wider sealed tip.
    const float turn=(model==Model::Mesa30NW||model==Model::Mesa30SW)?tau/4:-tau/4;
    for(float side:{-1.f,1.f}){
        surface(scene,49,32,[&](int i,float t){
            const float u=i/48.f, r=30.12f+14.49f*u;
            const float a=turn+side*.767f-.125f+.021f*sinf(u*5.8f+sheet.x);
            const float w=(.99f+.59f*ramp(.28f,.72f,u)+.09f*sinf(u*38+sheet.y))
                *ramp(0,.12f,u)*ramp(1,.77f,u);
            const float across=w*sinf(t);
            return pulp({r*sinf(a)+across*cosf(a),r*cosf(a)-across*sinf(a),
                         cone(r)+.14f+.74f*w*cosf(t)});
        },[](int){return M::Bakelite;});
    }
}
} // namespace studio::mesa30

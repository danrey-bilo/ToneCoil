#pragma once
// Heritage G12M, 20 W. Dimensions of the pressed frame and drilling follow
// Celestion's drawing. The fibre-formed profile is estimated from the front
// and oblique views. The cork is intentionally hidden in the assembled cab.
namespace studio {
namespace green {
constexpr float unit=320.f/309.f;
constexpr float pitch=297.f*.5f*unit;
constexpr float screw=7.9f*.5f*unit;
constexpr float cap=27.54f;
// Difference in cabinet depths over the rise of the upper panel (inches).
constexpr float slope=3.3125f/14.375f;
constexpr float centre=74.1f+15.875f*unit;
inline V facing(V point,bool inclined,bool inverse=false) {
    if(!inclined)return point;
    const float c=1.f/sqrtf(1+slope*slope);
    const float s=c*slope;
    // Rotate around the face of the plywood. The cap behind the tilted
    // cone then projects lower than the rim, without stretching the image.
    if(inverse){
        const float h=point.z-122.f;
        return {point.x,c*point.y-s*h,centre+s*point.y+c*h};
    }
    const float h=point.z-centre;
    return {point.x,c*point.y+s*h,122.f-s*point.y+c*h};
}
inline float cone(float r){
    return 1.82f+61.11f*powf(r/122.f,1.406f);
}
inline bool upper(Model m){return m==Model::GreenNW||m==Model::GreenNE;}
inline bool exists(Model m){return upper(m)||m==Model::GreenSW||m==Model::GreenSE;}
inline void build(Scene& scene,Model model) {
    const bool incline=upper(model);
    const float turn=(model==Model::GreenNW||model==Model::GreenSW)?tau/4:-tau/4;
    const auto pose=[=](V p){return facing(p,incline);};
    const auto form=[&](Material m,const std::vector<Ring>& section,int segments=512){
        lathe(scene,m,section,plain,pose,segments);
    };
    form(M::Frame,{{0,1},{126,1},{135,51},{143,60.5f},{151,61.1f},
        {158,61.8f},{159.7f,62.2f},{160,62.65f},{160,64.12f},{159.86f,64.56f},
        {159.53f,64.68f},{158.72f,64.51f},{157.6f,64.3f},{139,64.22f},
        {134,62.16f},{131,6},{0,6}});
    // Four pieces of cork with open notches above the mounting holes.
    lathe(scene,M::Felt,{{146,63},{158,63},{158.64f,64.67f},{158.7f,73.26f},
        {158.11f,73.93f},{157.4f,74.14f},{153,74.26f},{148,74.19f},
        {146,74.07f},{145.15f,73.61f},{144.84f,72.99f},{144.3f,65.02f},{146,63}},
        plain,[=](V p){
            const float dx=std::abs(std::remainder(atan2f(p.x,p.y)-tau/8,tau/4)*pitch);
            const float r=sqrtf(p.x*p.x+p.y*p.y);
            const float inset=(1-ramp(2.15f,6.1f,dx))*ramp(144.7f,158.7f,r);
            const float scale=1.f-12.65f*inset/r;
            return pose({p.x*scale,p.y*scale,p.z+.113f*sinf(.19f*p.x)*sinf(.42f*p.y)});
        },2048);
    for(int i=0;i<4;i++){
        const float theta=tau*(i+.5f)/4;
        const V axis{pitch*sinf(theta),pitch*cosf(theta),64.33f};
        const auto place=[=](V p){return pose(p+axis);};
        lathe(scene,M::Frame,{{0,-.3f},{screw+.72f,-.3f},{screw+.64f,.32f},
            {screw+.31f,.42f},{screw,.13f},{0,.09f}},plain,place,80);
        lathe(scene,M::Slot,{{0,.09f},{screw,.095f},{screw,.21f},{0,.22f}},plain,place,80);
    }
    // Shallow, lacquered double roll. The adhesive follows the cone right
    // up to the raw paper, with no bright exposed flat between the two.
    std::vector<Ring> edge{{116,51},{145,52},{145.24f,65.13f},{144.8f,65.55f},
        {140.3f,65.98f},{138.7f,65.46f},{138.12f,64.52f}};
    for(int i=0;i<=84;i++){
        const float t=i/84.f;
        const float z=(1.f-cosf(tau*2.f*t))*(1.59f+.69f*t);
        edge.push_back({138.04f-14.57f*t,64.4f+z-1.11f*t});
    }
    edge.push_back({122.2f,63.26f});
    edge.push_back({120.13f,62.12f});
    edge.push_back({118.8f,60.86f});
    edge.push_back({115.8f,58.17f});
    form(M::Surround,edge);
    // Eight pressed ribs fade in toward the outer edge of the paper.
    std::vector<Ring> paper;
    for(int i=0;i<=362;i++){
        const float r=122.4f-.284f*i;
        float z=cone(r);
        for(int j=0;j<8;j++){
            const float d=r-(68.73f+5.73f*j);
            z+=(.63f+.034f*j)*lobef(d/1.49f)-.37f*lobef((d+2.25f)/1.44f);
        }
        paper.push_back({r,z});
    }
    paper.push_back({0,cone(0)});
    form(M::Paper,paper);
    const float z=cone(cap);
    std::vector<Ring> cloth{{0,3},{cap-2,z-3},{cap+.4f,z+.46f},
        {cap+.06f,z+1.15f},{cap-.44f,z+1.44f},{cap-1.25f,z+1.09f},
        {cap-1.89f,z+.96f},{cap-2.14f,z+1.26f}};
    for(int i=0;i<=60;i++){
        const float t=1-i/60.f;
        cloth.push_back({(cap-2.31f)*t,z+1.36f+9.81f*(1-t*t)});
    }
    form(M::DustCap,cloth);
    // A pair of insulated lead-outs bedded into glue on the sloped cone.
    // The terminals are mounted on the cabinet's inner side of each basket.
    for(float side:{-1.f,1.f}){
        surface(scene,56,48,[&](int i,float t){
            const float f=i/55.f;
            const float theta=turn+side*(.756f+.018f*sinf(f*4.32f)+.031f*side);
            const float r=27.18f+12.39f*f;
            const float width=1.2f*ramp(0,.098f,f)*ramp(1.f,.88f,f)*(1.02f+.052f*cosf(f*41));
            const float across=width*sinf(t);
            return pose({r*sinf(theta)+across*cosf(theta),r*cosf(theta)-across*sinf(theta),
                         cone(r)+.16f+.96f*width*cosf(t)});
        },[](int){return M::Bakelite;});
    }
}
} // namespace green
} // namespace studio

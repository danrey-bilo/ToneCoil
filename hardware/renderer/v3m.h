#pragma once
namespace studio::v3m {
// Carvin uses a flat bar with circular ends over a turned, polished shoulder.
// The stripe crosses the crest and returns down the outer wall. Coordinates
// are in shaft space, with zero at twelve o'clock.
inline void bar(Scene& scene){
    turned(scene,M::Bakelite,{
        {0,2.1f},{97,2.1f},{100.65f,3.8f},{101.71f,5.1f},{102,6.65f},
        {102.32f,9},{102.13f,20.2f},{101.83f,24.3f},{101.24f,27.32f},
        {99.81f,30.23f},{97.44f,32.14f},{94.4f,33.42f},
        {90.2f,34.8f},{85.8f,36.07f},{80.38f,37.28f},{73.8f,38.33f},
        {66,39.17f},{58,39.72f},{51,40.12f},{42,40.29f},{0,40.52f}
    });
    // The two long sides are almost parallel. Cast the short sides as a
    // true circular arc of the drum, including the draft and the narrow lip.
    std::vector<Ring> rows={
        {95,11,45},{100,11,50.75f},{100.46f,23,50.84f},
        {100.62f,36,50.39f},{100.41f,41.35f,49.46f},{100.17f,46,49.04f},
        {100.1f,63,48.69f},{99.9f,83,48.34f},{99.63f,106,48.05f},
        {99.44f,120,47.87f},{99.35f,125.7f,47.85f},{99.1f,128.2f,47.59f},
        {98.75f,129.22f,47.29f},{97.85f,130.3f,46.38f},
        {96.94f,130.93f,45.46f},{95.94f,131.27f,44.47f},{94.7f,131.42f,43.32f}
    };
    for(int i=79;i>=0;--i){
        const float k=i*.0125f;
        rows.push_back({94.7f*k,131.42f+.66f*(1-k*k),43.32f*k});
    }
    surface(scene,int(rows.size()),376,[&](int i,float t){
        const auto [r,z,w]=rows[i];
        const float u=sinf(t),v=cosf(t);
        const float a=w/std::max(.0001f,std::abs(u)),b=r;
        const float chamfer=std::min(w*.3f,12.f);
        const float d=std::min(a,b)-.25f*chamfer*sq(std::max(0.f,1.f-std::abs(a-b)/std::max(.001f,chamfer)));
        const float x=d*u,y=d*v;
        const float tip=ramp(4.5f,7.9f,y)*ramp(8.97f,6.64f,std::abs(x));
        const float draft=1.74f*sq(x/45.f)+1.08f*sq(y/97.f);
        const float sink=.85f*tip*ramp(28,66,z);
        return V{x,y-sink*ramp(129.5f,126.f,z),z-draft-sink*ramp(126.f,130.f,z)};
    },[](int){return M::Wing;});
}

inline void toggle(Scene& scene,float pose){
    // A round bezel, short locknut and chrome baton. No vinyl sleeve.
    washer(scene,99.9f,8.15f,M::Steel);
    hexNut(scene,100.3f,8.65f,19.5f,65.1f,M::Nickel,.413f);
    turned(scene,M::Ring,{{51,15},{63,15},{64,29},{62.45f,30.13f},{64.3f,31.23f},
       {64.3f,32.3f},{62.25f,33.3f},{64.1f,34.54f},{64.12f,35.9f},
       {62.12f,37.1f},{63.8f,38.05f},{63.65f,39.4f},{61.8f,41.2f},{57.1f,42.34f},
       {54.3f,42.7f},{52.9f,42.57f},{50.7f,42.03f},{48.7f,40.25f},{48,35},{51,15}});
    turned(scene,M::Slot,{{0,22},{50,22},{50,39},{47,40.1f},{39,38},{0,31}});
    turned(scene,M::Gasket,{{0,26},{46,26},{44,32},{41,35.5f},{36,38},{22,41},{0,41.4f}});
    const auto pitch=[](float v){return mix(-.652f,.522f,v);};
    const auto axis=[=](V p){
        auto q=p.pitch(pitch(pose));
        return V{q.x+.029f*q.z,q.y,q.z+34.f};
    };
    lathe(scene,M::Polished,{{0,-5},{18,-5},{22.04f,14.f},{22.86f,35},
        {24.5f,81},{26.89f,133},{29.77f,172},{31.38f,189.5f},
        {32.25f,198.8f},{32.6f,206.3f},{32.32f,211.32f},
        {31.18f,216.14f},{29.45f,220.3f},{26.38f,224.85f},
        {22.58f,228.18f},{17.88f,231.31f},{12.7f,233.84f},
        {7.36f,235.25f},{2.91f,236.05f},{0,236.11f}},plain,axis,184);
}

inline void mains(Scene& scene,float pose) {
    std::vector<Ring> rows={{0,-13},{.87f,-13},{.992f,-8},{1,0},{1,19},
        {1,36},{.9989f,38.9f},{.995f,41.4f},{.987f,43},{.972f,44.27f},
        {.95f,45.33f},{.922f,45.72f},{.889f,46.05f}};
    for(int k=100;k>=0;k--)rows.push_back({.0088f*k,46.08f});
    surface(scene,int(rows.size()),256,[&](int i,float t){
        auto [r,z,d]=rows[i];
        const float a=sinf(t),b=cosf(t);
        const float f=r*std::pow(std::pow(a,8.f)+std::pow(b,8.f),-.125f);
        const float x=a*f,y=b*f;
        const float lip=14.85f*sq(y)+2.35f*sq(sq(y))-3.72f*sq(x);
        return V{85.1f*x,120.6f*y,z-12.5f+lip*ramp(-7,37,z)}.pitch((pose-.5f)*.535f)+V{0,0,12.5f};
    },[](int){return M::Mould;});
}

// Horizontal grooves cut in the injection-moulded power-mode slide.
inline void ribbed(Scene& scene) {
    const std::vector<Ring> rows={{0,1},{.972f,1},{1,4},{1,41},{.994f,48},
         {.978f,52},{.953f,55},{.926f,57.4f},{.901f,58.8f},{.864f,59.9f}};
    const int base=int(rows.size());
    surface(scene,base+150,288,[&](int i,float t){
        const float r=i<base?rows[i].r:.864f*(1-(i-base+1)/150.f);
        const float a=sinf(t),b=cosf(t);
        const float f=r*std::pow(std::pow(a,24.f)+std::pow(b,24.f),-1.f/24.f);
        const float x=98*f*a,y=122*f*b;
        const float depth=ramp(.874f,.737f,r);
        const float rise=.5f+.5f*cosf(.19545f*y);
        const float z=i<base?rows[i].z:59.9f+10.27f*rise*depth;
        return V{x,y,z};
    },[](int){return M::Mould;});
}
} // namespace studio::v3m

#pragma once
// Period pressed-steel frame with gasket, treated cloth surround, ribbed paper
// cone and cloth dust cap. Seen through the original grille in placement mode.
namespace studio {
struct ConeProfile {
    float capRadius, domeHeight, slope, ribsAt;
    int ribs, holes;
};
// A visual profile describes the parts visible from the front only.
// The measured audio aperture and IR identifiers are never derived from it.
inline ConeProfile driver(Model model) {
    switch (model) {
        case Model::Weber8: return {25.f,11.f,1.56f,72.f,0,4};
        case Model::Legend15: return {31.f,14.f,1.37f,62.f,7,8};
        case Model::Silver12: return {43.f,19.f,1.1f,81.f,2,8};
        case Model::Vintage30: return {30.7f,12.f,1.31f,69.f,8,4};
        case Model::British12: return {37.f,16.f,1.24f,49.f,12,4};
        case Model::Heavy12: return {57.f,21.f,1.17f,76.f,5,8};
        case Model::Alnico12: return {28.f,11.f,1.39f,48.f,10,8};
        default: return {36.f,15.f,1.42f,56.f,9,8};
    }
}
// Front-mounted EVM-style cast basket. Nominal 12-inch diaphragm,
// 310 mm outside diameter, eight 7.1 mm holes on a 294 mm circle.
// The pan heads are a separate layer so the mounting can be inspected.
inline void shadowBasket(Scene& scene){
    turned(scene,M::Frame,{{0,1},{141,1},{144,49},{153,53},{157,55},{159.6f,55.8f},
        {160,57},{160,62.2f},{159.5f,63.4f},{158.4f,63.52f},{157.4f,62.7f},{157,62},
        {141,62},{137,59.7f},{134,50},{134,5},{0,5}});
    // Reflect the small scallops on both sides of each mounting ear.
    lathe(scene,M::Felt,{{143,61.92f},{156.9f,61.8f},{157,67.1f},{156.63f,67.93f},
        {155.65f,68.18f},{145.15f,68.1f},{143.3f,67.89f},{142.84f,67.32f},{142.77f,64.14f},{143,61.92f}},
        plain,[](V p){
            const float dx=std::remainder(atan2f(p.x,p.y),tau/8)*151.74f;
            float radius=sqrtf(p.x*p.x+p.y*p.y);
            float notch=ramp(.009f,0.f,dx*dx*.000049f)*ramp(143.f,157.f,radius);
            float scale=1-9.16f*notch/radius;
            return V{p.x*scale,p.y*scale,p.z+.12f*sinf(.6f*p.x)*sinf(.29f*p.y)};
        },1536);
    for(int i=0;i<8;i++){
        float theta=tau*i/8.f;
        V offset{151.742f*sinf(theta),151.742f*cosf(theta),62};
        auto place=[=](V p){return p+offset;};
        lathe(scene,M::Gunmetal,{{0,0},{5.45f,0},{5.14f,.38f},{4.52f,.42f},{3.92f,.26f},{3.61f,.08f},{0,.08f}},plain,place,96);
        lathe(scene,M::Slot,{{0,0},{3.65f,.06f},{3.59f,.42f},{0,.42f}},plain,place,96);
    }
    // Shallow, doped three roll suspension, dark flat cone and glued cap.
    std::vector<Ring> surround{{107,41},{143,41},{143.06f,62.4f},{142.7f,64.1f},
        {141,64.1f},{139,63.2f},{138.8f,61.94f}};
    for(int i=0;i<=120;i++){
        float t=i/120.f;
        float z=61.1f+3.9f*(.5f-.5f*cosf(t*tau*3.f))-2.3f*t;
        surround.push_back({138.7f-20.5f*t,z});
    }
    surround.push_back({116,58.6f});
    surround.push_back({115,58.83f});
    surround.push_back({113,57.94f});
    surround.push_back({109.26f,55.2f});
    turned(scene,M::Surround,surround,512);
    std::vector<Ring> paper;
    for(int i=0;i<=270;i++){
        float t=i/270.f;
        paper.push_back({114.f*(1-t),9+49*powf(1-t,1.075f)});
    }
    turned(scene,M::Paper,paper,512);
    std::vector<Ring> cap{{0,9},{45,17},{47,27.78f},{47.45f,28.7f},
        {47.11f,29.24f},{46.7f,29.96f},{46.12f,30.23f},{45.3f,29.96f}};
    for(int i=0;i<=48;i++){
        float t=1-i/48.f;
        cap.push_back({t*45.f,29.95f+16.29f*(1-t*t)});
    }
    turned(scene,M::DustCap,cap);
}
// Front of a G12T-75. In a straight 1960B all four stamped baskets are
// rear mounted. The reveal in the baffle is smaller than the bolt circle.
// 320 model units = 309 mm. Keep the four gasket joints on the holes and
// leave an uninterrupted, dark lip on the inside of the circular cutout.
inline void ceramicBasket(Scene& scene){
    constexpr float units=320.f/309.f;
    constexpr float pitch=297.f*.5f*units;
    constexpr float drill=7.9f*.5f*units;
    constexpr float cap=98.42f*.5f*units;
    turned(scene,M::Frame,{{0,1},{126,1},{135,51},{143,60.5f},{151,61.1f},
        {158,61.8f},{159.7f,62.2f},{160,62.65f},{160,64.12f},{159.86f,64.56f},
        {159.53f,64.68f},{158.72f,64.51f},{157.6f,64.3f},{139,64.22f},
        {134,62.16f},{131,6},{0,6}},512);
    lathe(scene,M::Felt,{{143,63},{158,63},{158.47f,64.67f},{158.58f,72.9f},
        {158.19f,73.64f},{157.49f,73.91f},{154.2f,74.18f},{152,74.22f},
        {146,74.15f},{143.39f,73.96f},{142.51f,73.52f},{142.02f,72.64f},
        {141.84f,65.8f},{142.5f,63.97f},{143,63}},
        plain,[=](V p){
            const float dx=std::abs(std::remainder(atan2f(p.x,p.y)-tau/8,tau/4)*pitch);
            const float radial=sqrtf(p.x*p.x+p.y*p.y);
            // Quarter gasket relieved around the holes on the outer edge.
            const float inset=(1-ramp(1.6f,5.9f,dx))*ramp(142.f,158.f,radial);
            const float scale=1.f-11.31f*inset/radial;
            return V{p.x*scale,p.y*scale,p.z+.09f*sinf(.19f*p.x)*sinf(.42f*p.y)};
        },2048);
    for(int i=0;i<4;i++){
        const float theta=tau*(i+.5f)/4;
        const V axis{pitch*sinf(theta),pitch*cosf(theta),64.33f};
        auto place=[=](V p){return p+axis;};
        lathe(scene,M::Frame,{{0,-.3f},{drill+.72f,-.3f},{drill+.58f,.26f},
            {drill+.3f,.33f},{drill,.14f},{0,.09f}},plain,place,80);
        lathe(scene,M::Slot,{{0,.09f},{drill,.095f},{drill,.21f},{0,.22f}},plain,place,80);
    }
    // Treated paper suspension transitions into the cone without a pale
    // metal ledge. Fade the corrugation near the flat glued margin.
    std::vector<Ring> surround{{107,51},{142,50},{142.24f,65.05f},{141.9f,65.84f},
        {141.37f,66.39f},{139.67f,66.44f},{138.6f,65.79f},{138.2f,64.32f}};
    for(int i=0;i<=124;i++){
        const float t=i/124.f;
        const float fold=(1.f-cosf(tau*3.f*t))*(1.93f-.36f*t);
        surround.push_back({138.12f-23.53f*t,64.07f+fold-2.37f*t});
    }
    surround.push_back({113.1f,61.92f});
    surround.push_back({110.21f,61.53f});
    surround.push_back({107.15f,60.22f});
    turned(scene,M::Surround,surround,512);

    auto rise=[](float r){return 3.f+58.75f*powf(r/111.f,1.235f);};
    std::vector<Ring> diaphragm;
    for(int i=0;i<=316;i++){
        const float r=111.6f-.235f*i;
        float z=rise(r);
        for(int j=0;j<8;j++){
            const float distance=r-(72.3f+4.74f*j);
            z+=(.62f+.039f*j)*lobef(distance/1.26f)-.324f*lobef((distance+1.79f)/1.07f);
        }
        diaphragm.push_back({r,z});
    }
    diaphragm.push_back({0,rise(0)});
    turned(scene,M::Paper,diaphragm,512);
    const float h=rise(cap);
    std::vector<Ring> dome{{0,3},{cap-2,h-3},{cap+.4f,h+.46f},
        {cap+.06f,h+1.15f},{cap-.44f,h+1.44f},{cap-1.11f,h+1.08f},
        {cap-1.84f,h+.93f},{cap-2.49f,h+1.28f}};
    for(int i=0;i<=54;i++){
        const float t=1-i/54.f;
        dome.push_back({(cap-2.76f)*t,h+1.34f+18.28f*(1-t*t)});
    }
    turned(scene,M::DustCap,dome,512);
}
inline void speaker(Scene& scene,Model model){
    if(model==Model::Ceramic12) return ceramicBasket(scene);
    if(model==Model::Shadow12) return shadowBasket(scene);
    const auto voice = driver(model);
    const bool vintage30=model==Model::Vintage30;
    turned(scene,M::Frame,{{0,1},{140,1},{145,53},{152,53},{156,56},{159,62},{160,65},{160,67},{159,69.4f},
        {158,70.3f},{157,70.7f},{156,70.55f},{155,69.8f},{154,68},{152,67},{144,67},
        {138.5f,66.4f},{135.5f,64},{133,60},{130,5},{0,5}});
    lathe(scene,M::Felt,{{139,14},{154,14},{155.2f,15.2f},{155.7f,30.5f},
        {155.45f,32.15f},{154.8f,33.1f},{154,33.5f},{151,33.75f},{148,33.4f},
        {145,33.57f},{141,33.42f},{139.5f,33.1f},{138.6f,32.28f},{138.1f,31.25f},
        {138.05f,16},{139,14}},plain,[](V p){return p+V{0,0,52};});
    for(int i=0;i<voice.holes;i++){
        float theta=tau*(i+.5f)/voice.holes;
        const float pitch=vintage30?160.f*297.f/309.f:146.8f;
        V offset{pitch*sinf(theta),pitch*cosf(theta),52};
        auto place=[=](V p){return p+offset;};
        lathe(scene,M::Frame,{{0,33},{5.45f,33},{5.9f,33.3f},{5.65f,34.8f},
            {4.7f,35.8f},{3.6f,35.65f},{3.1f,35.45f},{2.92f,34.36f},{0,34.f}},plain,place,96);
        lathe(scene,M::Slot,{{0,34.08f},{2.9f,34.08f},{2.8f,34.45f},{0,34.47f}},plain,place,64);
    }
    std::vector<Ring> cone{{109.4f,9.5f},{139,10},{139,16},{138.4f,17},{137.7f,17.45f},{135,17.3f},
        {133.1f,18.12f},{131.9f,20.8f},{130.4f,24.45f},{128,26.8f},{125.5f,27.28f},
        {123.9f,26.33f},{122.7f,24.9f},{121.9f,23.36f},{120.4f,22.37f},{119,22.8f},
        {117,23.5f},{115.8f,24.8f},{114,25.25f},{112,24.23f},{110.85f,22.1f},{109,20.7f}};
    // Set the cone below the front gasket by lifting the rim and defining the
    // cone dish in a local recess. No part of the driver projects past the cloth.
    if(vintage30) {
        cone={{111,8},{139,8},{139,15},{138,16},{137.7f,18.1f}};
        for(int i=0;i<=108;i++){
            const float t=i/108.f;
            cone.push_back({137.55f-19.56f*t,18.2f+1.9f*(1-cosf(3*tau*t))+2.15f*t});
        }
        cone.push_back({116,21.32f});
        cone.push_back({111.2f,21.49f});
        cone.push_back({108.f,20.23f});
    }
    for(auto& ring:cone)ring.z+=52;
    turned(scene,M::Surround,cone,512);
    std::vector<Ring> diaphragm;
    for(int j=0;j<=300;j++){
        float r=109.5f-j*.345f;
        float z=13+60*powf(r/110,voice.slope);
        float ripple=0;
        for(int i=0;i<voice.ribs;i++){
            float phase=r-voice.ribsAt-(109-voice.ribsAt)*i/voice.ribs;
            ripple+=vintage30 ? .69f*lobef(phase/1.26f)-.43f*lobef((phase+1.74f)/1.32f)
                             : .93f*lobef(phase/.85f)-.56f*lobef((phase+1.23f)/.92f);
        }
        diaphragm.push_back({r,z+ripple});
    }
    diaphragm.push_back({0,13});
    turned(scene,M::Paper,diaphragm,400);
    const float d=voice.capRadius;
    const float ground=13+60*powf(d/110,voice.slope);
    std::vector<Ring> dome{{0,13},{d-1,ground-3},{d,ground+.23f},{d-.7f,ground+1.47f},
                           {d-1.6f,ground+1.85f},{d-2.2f,ground+1.07f}};
    for (int i=0;i<=36;i++){
        float t=1-i/36.f;
        dome.push_back({t*(d-2.65f),ground+1.35f+voice.domeHeight*(1-t*t)});
    }
    turned(scene,M::DustCap,dome);
}
} // namespace studio

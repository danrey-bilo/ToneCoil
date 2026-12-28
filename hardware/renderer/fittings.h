#pragma once
// Metalwork in the same scene units as the dials. Lever poses share a fixed
// washer, threaded boss and hex nut. Only the handle pivots inside the seal.
namespace studio {
inline void washer(Scene& scene,float r,float z,Material material) {
    turned(scene,material,{{0,.75f},{r-3.f,.75f},{r-1.f,1.15f},{r,2.1f},
        {r,z-1.6f},{r-.8f,z-.55f},{r-1.9f,z},{r-4,z+.25f},{r-15,z+.45f},{r-34,z+.65f},{0,z+.65f}});
}
inline void hexNut(Scene& scene,float r,float base,float height,float inside,Material metal,float angle=0) {
    // Chamfer the intersections between the flats and the circular turned bevels.
    const auto hex=[=](float t,float){
        float phase=std::remainder(t-angle,tau/6);
        float at=std::abs(phase);
        float rounding=std::max(0.f,at-.467f);
        return (1.f-.8660254f/cosf(phase)+rounding*rounding*4.3f)/.1339746f;
    };
    float top=base+height, flat=r*.1339746f;
    lathe(scene,metal,{{inside,base},{r-flat-2,base},{r-2,base+.5f,flat-1.5f},{r,base+2.25f,flat},
        {r,top-5,flat},{r-.35f,top-4,flat},{r-1.45f,top-3.1f,flat-.85f},{r-4,top-2,flat-2.8f},
        {r-flat-.3f,top-.65f,1.1f},{r-flat-1.9f,top},{r-flat-3,top+.1f},
        {r-flat-4,top+.18f},{inside+4,top+.18f},{inside+2,top+.15f},
        {inside+.86f,top-.38f},{inside,top-1.5f},{inside,base}},hex,unchanged,600);
}
inline void bush(Scene& scene,float radius,float bottom,float top,Material m) {
    float r=radius;
    turned(scene,m,{{r-12,bottom},{r-1,bottom},{r,bottom+.4f},{r,top-5},
        {r-.5f,top-4.6f},{r-1.7f,top-4.25f},{r-.4f,top-3.6f},{r,top-2.5f},
        {r-.65f,top-1.7f},{r-2.2f,top-.25f},{r-3.1f,top},{r-7,top+.1f},
        {r-8,top-.35f},{r-10,top-2.1f},{r-10.35f,top-2.9f},{r-10.6f,bottom},{r-12,bottom}});
}
inline void flipSwitch(Scene& scene,bool mini,float fraction,bool horizontal=false) {
    const auto metal=mini?M::Chrome:M::Nickel;
    washer(scene,mini?89.f:108.f,7.7f,mini?M::Steel:M::Ring);
    hexNut(scene,mini?106.f:82.f,8.6f,mini?18:16,mini?56.f:52.f,metal,mini?.12f:.506f);
    bush(scene,mini?55.f:51.f,14,mini?35:34,mini?M::Polished:M::Nickel);
    turned(scene,M::Gasket,{{0,22},{42,22},{43,25},{43,29},{42.4f,30.5f},{40,32},
        {38,33.3f},{36,33.65f},{34,33.2f},{33,32.2f},{31,31.8f},
        {29,33.5f},{26,36.8f},{22,39.2f},{17,41.1f},{8,42},{0,42}});
    float a=mix(-.692f,.692f,fraction);
    // A horizontal toggle pivots across the panel, not around the viewer.
    // Keep the nut, gasket, key light and the receiver fixed.
    const auto pivot=[=](V p){
        V q=p.pitch(a);
        return (horizontal?V{q.y,-q.x,q.z}:q)+V{0,0,32};
    };
    if(mini && !horizontal) {
        lathe(scene,M::Polished,{{0,0},{14,0},{14.7f,38},{15.15f,68},{0,68}},plain,pivot);
        lathe(scene,M::Sleeve,{{0,56},{20,56},{22,57},{23,59},{23.6f,64},{25,77},
            {28,105},{32,153},{33.2f,168},{33,178},{32,184},{29.4f,190},{25.1f,194.65f},
            {20.8f,197.9f},{15.4f,200.3f},{9.5f,201.65f},{4,202.1f},{0,202.3f}},plain,pivot);
    }else{
        lathe(scene,M::Nickel,{{0,0},{14,0},{15.1f,21},{15.75f,43},{16.6f,65},
            {17.45f,97},{20.5f,127},{25.8f,162},{27.1f,174},{27.4f,181},
            {26.85f,186.4f},{25.6f,190.4f},{23,194.6f},{19.5f,198.8f},{15.2f,201.6f},
            {10.8f,203.5f},{6,204.7f},{0,205.15f}},plain,pivot);
    }
}
// Heavy two-position nickel toggle on the Mark III. The thin retaining
// washer only peeks out at the flats. Two rolled threads separate the
// chamfered nut from the bright mouth of the bushing.
inline void markToggle(Scene& scene,float fraction,bool mains,bool horizontal=false) {
    washer(scene,mains?104.5f:100.5f,6.1f,M::Steel);
    hexNut(scene,112.3f,6.7f,mains?28.35f:25.9f,66.1f,M::Nickel,mains?.461f:.136f);
    turned(scene,M::Ring,{{51,12},{64.7f,12},{65.1f,32},{63.1f,33.8f},
        {64,34.9f},{65.8f,35.6f},{65.6f,37.15f},{63.75f,38.2f},
        {63.1f,39.2f},{65.8f,40.5f},{65.85f,41.7f},{64.2f,43},{62.9f,43.85f},
        {65.25f,44.7f},{65.55f,46.6f},{64,47.8f},{63,48.4f},{61.8f,49.05f},
        {59.25f,49.65f},{55.45f,49.7f},{53,49.45f},{51.9f,48.1f},{50,46.45f},
        {49.1f,44.2f},{49,40},{49.1f,30},{51,12}});
    turned(scene,M::Slot,{{0,23},{54,23},{52,36},{49,42},{45.3f,43.3f},{42,41.9f},{39,38},{0,38}});
    turned(scene,M::Gasket,{{0,30},{41,30},{41,38},{38,41},{33,44},{25,46},{16,47},{0,47}});
    // The pivot stays in the socket throughout the throw. Camera parallax
    // and a slight cant are independent of handle rotation.
    const float a=horizontal ? mix(-.582f,.582f,fraction) : mains ? mix(-.652f,.554f,fraction) : mix(-.668f,.518f,fraction);
    const auto pivot=[=](V p){
        const V q=p.pitch(a);
        if(horizontal) return V{q.y,-q.x-.049f*q.z,q.z+36};
        return V{q.x+(mains?.06f:.029f)*q.z,q.y,q.z+36};
    };
    lathe(scene,mains?M::Chrome:M::Polished,{{0,-6},{20.5f,-6},{22,1},{22.55f,13},
        {22.8f,36},{23.6f,58},{25.1f,91},{26.8f,124},{28.98f,156},
        {30.7f,178},{31.3f,186},{31.4f,192},{31.15f,196.7f},{30,201.6f},
        {27.6f,206.35f},{23.85f,211.45f},{19.6f,215.05f},{15.15f,217.68f},
        {10.5f,219.45f},{6.25f,220.62f},{2.1f,221.1f},{0,221.12f}},plain,pivot);
}
// The five-slider bank has a satin, concave moulding, a narrow centre
// ridge and two tooling lips. Coordinates are relative to the slider stem.
inline void markFader(Scene& scene) {
    turned(scene,M::Slot,{{0,1},{27,1},{27,28},{0,28}});
    std::vector<Ring> section{{0,13},{.89f,13},{.951f,14},{.976f,16},{.996f,19},
        {1,25},{1,31},{.983f,33},{.966f,34},{.96f,39},{.948f,42.5f},
        {.966f,45},{.971f,50},{.965f,64},{.96f,69},{.951f,72},
        {.94f,75},{.923f,77.4f},{.902f,78.6f},{.88f,79.8f}};
    for(int k=100;k>=0;k--)section.push_back({.0087f*k,80.25f});
    surface(scene,int(section.size()),448,[&](int i,float t){
        const auto [r,z,d]=section[i];
        const float u=sinf(t),v=cosf(t);
        const float shape=std::pow(std::pow(u,16.f)+std::pow(v,16.f),-1.f/16.f);
        const float x=r*u*shape,y=r*v*shape;
        const float grip=(2.65f*sq(y)-1.12f*sq(x)+2.85f*ramp(.092f,.045f,std::abs(y)))*ramp(68,79,z);
        return V{117*x,68*y,z+grip};
    },[&](int){return M::Mould;});
}
inline void footSwitch(Scene& scene,float push) {
    washer(scene,119,6.6f,M::Chrome);
    turned(scene,M::Polished,{{0,6},{115,6},{115.8f,8},{115.9f,9},{114.5f,10.4f},{111,11},{0,11}});
    hexNut(scene,113.f,11.3f,21.f,78.4f,M::Nickel,.4575f);
    bush(scene,77,13,44,M::Polished);
    turned(scene,M::Slot,{{0,31},{69,31},{69,35},{67,37},{0,37}});
    float z=86-38*push;
    turned(scene,M::Chrome,{{0,34},{55,34},{57,34.4f},{57.5f,36},{57.4f,z-8},
        {61,z-7.5f},{62,z-7},{62.9f,z-6},{63.05f,z-4.8f},{62.7f,z-3.5f},{61.8f,z-2.3f},
        {60,z-1.1f},{58,z-.22f},{56.5f,z+.03f},{55,z-.6f},{0,z-.6f}});
    turned(scene,M::Steel,{{0,z-1},{55,z-1},{56.5f,z-.26f},{56.4f,z+.05f},{55.45f,z+.32f},
        {53,z+.62f},{48,z+.73f},{39,z+.95f},{28,z+1.15f},{17,z+1.3f},{0,z+1.41f}});
}
inline void socket(Scene& scene,float angle=.093f, int cell=-1) {
    // V3M input has a rubber washer. Line Out, Send and Return have a
    // black bushing. The two speaker outputs and FS22 have a bright thread.
    const bool insulated=cell==7 || cell==2 || cell==6;
    if(cell==1){
        // Insulating collar at the input, moulded over the steel rim.
        turned(scene,M::Gasket,{{0,1},{108,1},{111.6f,1.9f},{113,2.7f},{114,4.2f},
          {113.9f,5.6f},{113.3f,7.4f},{112,8.7f},{109,9.44f},{106.7f,9.5f},
          {100,9.07f},{97.42f,8.5f},{89,8.11f},{0,8.11f}});
    } else washer(scene,114,7.6f,M::Chrome);
    hexNut(scene,101,8.5f,17,62,M::Nickel,angle);
    if(cell>=0 && !insulated) {
        turned(scene,M::Polished,{{48,9},{60,9},{60,27},{58,28},{60,29},{60,30},
            {58,31},{60,32},{60,33},{58,34},{60,35},{60,36},{58.6f,37.7f},
            {57,38},{54,38.1f},{51,37.3f},{49,35.9f},{48,35},{48,9}});
    } else bush(scene,60,8,35,insulated?M::Mould:M::Polished);
    turned(scene,M::Slot,{{0,1},{51,1},{51,13},{47,13},{46,10},{0,10}});
    turned(scene,M::Sleeve,{{48,11},{49,11},{49,26},{48.7f,27.7f},
        {48.15f,28.3f},{46.2f,27.7f},{44.8f,26.8f},{44,24},{44,6}});
}
inline void sliderCap(Scene& scene) {
    // White moulded finger cap with a vaulted face, rolled ends and two
    // narrow polished rims. The slot and zero markings live on the panel.
    turned(scene,M::Gasket,{{0,1},{27,1},{31,3},{31,25},{0,25}});
    const std::vector<Ring> section={{0,18},{68,18},{72,19.5f},{75,23},{76,29},
        {76,44},{75.5f,48},{74.5f,52},{72.7f,55.8f},{70,59},{67,61.25f},
        {64,62.15f},{61.5f,62.65f},{59.25f,62.5f},{56.5f,61.65f},
        {52,60.9f},{47,60.48f},{41,60.51f},{34,60.79f},{27,61.2f},
        {19,61.85f},{9.5f,62.2f},{0,62.35f}};
    surface(scene,int(section.size()),420,[&](int i,float t){
        const auto [r,z,d]=section[i];
        const float u=signedPower(sinf(t),.84f);
        const float v=signedPower(cosf(t),.84f);
        return V{u*r,v*r*1.623f,z+sq(v)*r*.045f};
    },[](int){return M::Ivory;});
}
// Miniature pushbuttons. Keep the escutcheon separate so the panel
// recess does not shrink with the moving part. At full stroke only the
// chamfer and the top of the plunger are visible above the rim.
inline void pushKey(Scene& scene,Model model,float pose) {
    const bool mode=model==Model::KeyMode, glass=model==Model::KeyGlass;
    const bool circular=model==Model::KeyMetal||glass;
    const auto material=mode?M::Mould:(glass?M::Ruby:(circular?M::Silver:M::Ivory));
    const float h=mode?81.f-63.f*pose:61-49.5f*pose;
    const float scale=1-(mode?.076f:.127f)*pose;
    const float depth=glass?12.4f:(mode?2.49f:(circular?.87f:2.6f));
    const std::vector<Ring> profile={{0,.65f},{.9f,.65f},{.996f,.77f},{1,1.66f},
        {1,h-8.5f},{.997f,h-6.1f},{.989f,h-4},{.978f,h-2.8f},{.964f,h-1.6f},
        {.948f,h-.65f},{.921f,h-.13f},{.89f,h},{.795f,h},{.69f,h},
        {.59f,h},{.48f,h},{.36f,h},{.25f,h},{.16f,h},{.07f,h},{0,h}};
    const float exponent=mode?17.f:15.f;
    surface(scene,int(profile.size()),192,[&](int i,float t) {
        const auto [r,z,d]=profile[i];
        const float u=sinf(t),v=cosf(t);
        const float k=circular?1.f:std::pow(std::pow(std::abs(u),exponent)+
            std::pow(std::abs(v),exponent),-1.f/exponent);
        const float x=k*u*r, y=k*v*r;
        const float bulge=i<4?0.f:depth*(.84f-r*r);
        return V{scale*x*106.f,scale*y*(mode?55.5f:106.f),z+bulge};
    },[&](int){return material;});
}

// Moulded mains rocker. Only the key moves. The stationary escutcheon,
// internal light and silk screen belong to the receiving panel.
inline void rocker(Scene& scene,bool transparent,float pose) {
    // Radial profile of the cap in a section through its short side.
    std::vector<Ring> profile{{0,-12},{.92f,-12},{.98f,-8},{.99f,-4},{1.f,1.f},{1.f,28},
       {.999f,36},{.996f,37.5f},{.987f,39.6f},{.974f,41.2f},{.953f,42.4f},{.93f,42.94f}};
    for(int j=46;j>=0;j--) profile.push_back({j*.02f,43});
    const float a=(pose-.5f)*.535f;
    surface(scene,int(profile.size()),192,[&](int i,float t) {
        const auto [r,z,d]=profile[i];
        const float u=sinf(t), v=cosf(t);
        const float scale=r*std::pow(std::pow(u,16.f)+std::pow(v,16.f),-1.f/16.f);
        const float x=u*scale,y=v*scale;
        // A shallow finger saddle with a tiny crown across its width.
        float height=z+(13.6f*sq(y)-1.4f*sq(x))*ramp(-12,33,z);
        return (V{86*x,119*y,height-13}).pitch(a)+V{0,0,13};
    },[&](int){return transparent ? M::Ruby : M::Mould;});
}
} // namespace studio

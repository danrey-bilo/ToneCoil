#pragma once

// Rear chassis fittings. Surface outlines are extruded in the same scene
// coordinates, with the same studio reflection as the surrounding bushings.
namespace studio {
struct ShellSection {
    float x,y,z;
};
inline void moulding(Scene& scene,M material,V offset,
                     const std::vector<ShellSection>& cuts,float exponent=14.f,float slope=0) {
    surface(scene,int(cuts.size()),224,[&](int i,float angle){
        const auto [rx,ry,z]=cuts[i];
        const float u=sinf(angle),v=cosf(angle);
        const float k=powf(powf(std::abs(u),exponent)+powf(std::abs(v),exponent),-1.f/exponent);
        const float x=k*u,y=k*v;
        // Chamfer the two lower corners of the line input.
        const float scale=slope?std::min(1.f,slope/std::max(.01f,std::abs(x)-y)):1.f;
        return V{offset.x+x*rx*scale,offset.y+y*ry*scale,offset.z+z};
    },[&](int){return material;});
}
inline void block(Scene& scene,M m,V at,float w,float h,float z,float b,float e=15.f,float slope=0){
    moulding(scene,m,at,{{0,0,.1f},{w-b,h-b,.1f},{w,h,.45f},{w,h,z-b},
        {w-b*.1f,h-b*.1f,z-b*.57f},{w-b*.35f,h-b*.35f,z-b*.23f},
        {w-b*.75f,h-b*.75f,z-b*.04f},{w-b,h-b,z},
        {w-b*1.35f,h-b*1.35f,z},{w*.68f,h*.68f,z+.14f},{0,0,z+.19f}},e,slope);
}
inline void pedalPort(Scene& scene) {
    // Five sockets over a semicircle and a locating key at six o'clock on the V3M.
    turned(scene,M::Gasket,{{0,1},{106,1},{112,1.6f},{116,4},{116.3f,6},
        {116,8.5f},{115,10},{112,11},{0,11}});
    turned(scene,M::Mould,{{0,8},{111,8},{113,10},{113.8f,15},{113.6f,19},
        {112.8f,21.5f},{110.7f,23.5f},{108,24.5f},{103,25},{99.1f,25.15f},
        {98.5f,24.7f},{98,24.4f},{97.5f,25},{95,25.25f},{92,24.75f},{90.6f,24},
        {89.3f,22},{89,19},{89,12},{88,9.3f},{0,9.3f}});
    turned(scene,M::Slot,{{0,9.99f},{88.8f,10},{89,13.3f},{0,13.35f}});
    turned(scene,M::Nickel,{{84,13},{89.1f,13},{89.1f,20.8f},{88.93f,21.55f},
        {88.3f,21.85f},{87.5f,21.95f},{86.8f,21.62f},{86.45f,20.9f},
        {86.6f,18},{86,14},{84,13}});
    turned(scene,M::Mould,{{0,12},{68,12},{72.4f,14},{73.2f,15.9f},{73.1f,18.3f},
        {72.2f,20.2f},{70,21.35f},{67.8f,21.7f},{64,21.9f},{51,22.07f},
        {35,22.33f},{16,22.48f},{0,22.5f}});
    block(scene,M::Gasket,{0,-79,14},11.4f,11.8f,9.4f,1.5f,8);
    block(scene,M::Slot,{0,-68,21.4f},8.8f,8.4f,2.1f,.77f,9);
    for(int i=-2;i<=2;i++){
        const float a=i*45.f*rad;
        V offset={46.7f*sinf(a),46.7f*cosf(a),22.2f};
        auto at=[=](V p){return offset+p;};
        lathe(scene,M::Gasket,{{0,-1},{12,-1},{12,.2f},{11.55f,.52f},{10.55f,.73f},
            {9.9f,.62f},{7.8f,.08f},{0,.08f}},plain,at,116);
        lathe(scene,M::Brass,{{0,.09f},{8,.09f},{8.9f,.48f},{8.55f,.7f},
            {8.05f,.91f},{7.5f,.77f},{7.3f,.6f},{6.7f,.28f},{0,.1f}},plain,at,116);
        lathe(scene,M::Slot,{{0,.1f},{7.1f,.11f},{7.4f,.55f},{6.7f,.46f},{0,.215f}},plain,at,116);
    }
}
inline void mainsEntry(Scene& scene){
    // Outer moulded surround, upper fuse cartridge and its recessed grip.
    block(scene,M::Gasket,{},100,113,9.3f,3.8f,16);
    block(scene,M::Mould,{0,0,6},98.f,111,12,4,16);
    block(scene,M::Slot,{0,68,17},88,35.6f,2.4f,1.3f,12);
    block(scene,M::Gasket,{0,68,18},85,32.9f,4.7f,3,13);
    block(scene,M::Mould,{0,68,20},80,29.3f,3.6f,1.8f,16);
    block(scene,M::Slot,{0,67,23},50,16.3f,2,1.2f,9);
    for(const int x:{-35,35}){
        block(scene,M::Gasket,{float(x),67,24},12.4f,13.4f,5.2f,2.4f,9);
        block(scene,M::Mould,{float(x),67,27},8.9f,11.9f,3.4f,2.1f,11);
    }
    // C14 well. The lower corners are cut back, unlike the rectangular
    // cartridge. Three separate chamfered nickel blades sit below the lip.
    const V centre={0,-34,17};
    moulding(scene,M::Mould,centre,{{79,60,.2f},{91,65,.2f},{91,65,3},
        {90.4f,64.4f,7},{89.6f,63.6f,8.2f},{88.6f,62.6f,9},
        {86,60,9.2f},{84.5f,58.4f,8.8f},{83.8f,57.7f,8},
        {83,57,6.6f},{81,55.7f,1.8f},{80,55,1.f}},22,1.53f);
    block(scene,M::Slot,{0,-34,17.4f},82.3f,56.9f,2.5f,1.1f,24,1.53f);
    for(int i=-1;i<=1;i++){
        const V at={46.f*i,i ? -24.f:-58.f,19};
        block(scene,M::Gasket,at,11,19,3.8f,2.3f,7);
        block(scene,M::Slot,at+V{0,0,3.5f},8.3f,16.4f,2.7f,1.1f,10);
        block(scene,M::Nickel,at+V{0,0,4.8f},5.6f,13.2f,i?6.6f:7.7f,2.8f,8);
    }
}

// Four independent cross recesses. The washer, reflections and cast shadow
// stay in the same orientation even when neighbouring screws are clocked
// differently. Remove metal along the cross with a tapered driver profile.
inline void panHead(Scene& scene,float pose) {
    washer(scene,110,7,M::Steel);
    turned(scene,M::Gasket,{{0,8},{97,8},{99,9},{99,13},{96,14},{0,14}});
    turned(scene,M::Nickel,{{0,11},{95,11},{98,12},{100,15},{100,19},{99,23},
       {96,27},{93,30},{89,32.8f},{84,35.6f},{81,36.98f},{80,37.42f}});
    const float spin=(8+pose*67)*rad;
    surface(scene,132,280,[&](int i,float t) {
        const float r=80.3f*(1.f-i/131.f);
        const float x=r*sinf(t),y=r*cosf(t);
        const float a=std::abs(r*sinf(t-spin)),b=std::abs(r*cosf(t-spin));
        const float width=std::min(a,b),length=std::max(a,b);
        const float rim=10.4f+5.1f*ramp(31,11,length);
        const float side=ramp(rim+4.4f,rim-1.6f,width)*ramp(54.f,49.f,length);
        const float valley=side*(8.1f+18.6f*ramp(50,5,length));
        return V{x,y,54.1f-16.7f*sq(r/80.f)-valley-3.1f*ramp(17,5,r)};
    },[](int){return M::Nickel;});
}
} // namespace studio

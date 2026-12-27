#pragma once
namespace studio {
// The anodised insert wraps the end of a narrow, ribbed moulding.
// Keeping the flange and inlay on the same axis preserves the fine dark
// line of the joint even in a low-angle view across the second row.
inline void jvmDial(Scene& scene){
    constexpr int ribs=28;
    auto flutes=[](float t,float){
        float f=.5f-.5f*cosf(ribs*t);
        return f*(.65f+.35f*f);
    };
    lathe(scene,M::Fluted,{
        {0,2.1f},{78.3f,2.1f},{83.4f,2.8f,2.6f},{87.7f,3.8f,4.2f},
        {89.3f,5.3f,5.4f},{89.6f,7.1f,5.7f},{89.45f,18.f,5.74f},
        {88.1f,77,5.69f},{86.9f,114,5.61f},{86.6f,121.8f,5.51f},
        {86.35f,124.4f,5.f},{85.8f,125.9f,4.25f},{84.7f,126.55f,3.15f},
        {82.9f,127.1f,1.66f},{80.8f,127.4f,.42f},{79.3f,127.6f},
        {79.2f,128.8f},{78.f,129.2f},{0,129.2f}
    },flutes,unchanged,ribs*18);
    turned(scene,M::Copper,{
        {0,128.1f},{78.6f,128.1f},{80.4f,128.5f},{81.3f,129.1f},
        {81.55f,130.3f},{81.43f,139.4f},{81.3f,140.85f},{81.04f,141.55f},
        {80.5f,142.17f},{79.95f,142.6f},{78.65f,143.17f},{77.83f,143.24f},
        {76.73f,143.22f},{76.12f,143.15f},{75.7f,143.12f},{74.9f,143.16f},
        {72.f,143.15f},{65,143.12f},{41,143.06f},{29,143.03f},{14,143.02f},{0,143}
    },448);
}

// Red translucent snap-in paddle. The central transverse reflection is
// the image of the strip softbox on the concave part of a moving lens.
inline void jvmPower(Scene& scene,float pose){
    std::vector<Ring> section{{0,-14},{.91f,-14},{.97f,-8},{.99f,-3},{1,6},
        {1,35},{.999f,38.2f},{.997f,39.8f},{.991f,41.1f},{.982f,42.1f},
        {.972f,42.7f},{.96f,42.97f}};
    for(int j=63;j>=0;--j) section.push_back({j*.015f,43});
    const float a=(pose-.5f)*.535f;
    surface(scene,int(section.size()),224,[&](int i,float t){
        const auto [r,z,d]=section[i];
        const float u=sinf(t),v=cosf(t);
        const float k=r*std::pow(std::pow(u,26.f)+std::pow(v,26.f),-1.f/26.f);
        const float x=k*u,y=k*v;
        // The moulded window is concave. Keep the two outer lips at
        // their original height and bring the centre towards the pivot.
        float height=z+(42.f*sq(y)-24.f-.95f*sq(x))*ramp(-12,33,z);
        height-=.734f*lobef((std::abs(y)-.837f)/.023f)*ramp(37,43,z);
        return V{86*x,119*y,height-13}.pitch(a)+V{0,0,13};
    },[](int){return M::Ruby;});
}
} // namespace studio

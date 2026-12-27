#pragma once
// Wide Ultimate Octave. The ivory bar and its round skirt were moulded
// as one piece. The short black fill runs along the raised end only.
namespace studio {
inline void octaveBar(Scene& scene){
    turned(scene,M::Ivory,{{0,1.3f},{85.3f,1.3f},{88.7f,1.74f},{90.9f,2.95f},
        {92.4f,5.1f},{92.85f,7.36f},{92.65f,10.5f},{91.9f,21.5f},{90.27f,28.6f},
        {89.1f,30.74f},{87.28f,32.4f},{84.09f,34.4f},{78.9f,36.4f},
        {73,37.58f},{66,38.67f},{58,39.6f},{45,40.5f},{30,41.1f},{0,41.6f}});
    // Section through the scalloped ends. Sweep the rounded rectangle on
    // the horizontal axis so the two ends carry the same mould radius.
    constexpr float sections[][5]={
      {-94.8f,0,66,66,.85f},{-94.5f,8,46,87,.68f},{-93.1f,16.9f,32,103,.51f},
      {-90.5f,27.7f,25,109.7f,.44f},{-87.7f,34.9f,23,113.1f,.37f},
      {-84,38.9f,21,114.72f,.28f},{-79,39.97f,20,115.5f,.255f},
      {-63,40.46f,20,116.6f,.241f},{-36,40.65f,20,117.35f,.239f},
      {0,40.94f,20,117.73f,.237f},{36,40.62f,20,117.42f,.239f},
      {64,40.54f,20,116.47f,.241f},{79,40.1f,20,115.41f,.254f},
      {84,38.67f,21,114.64f,.29f},{87.7f,34.4f,23,113.1f,.363f},
      {90.4f,27.61f,25,109.89f,.422f},{93.1f,16.9f,32,103.1f,.519f},
      {94.5f,8.2f,46,87,.67f},{94.8f,0,66,66,.85f}
    };
    constexpr int n=int(std::size(sections)), cuts=6;
    surface(scene,(n-1)*cuts+1,224,[&](int row,float theta){
        const int i=std::min(n-2,row/cuts);
        auto at=[&](int j){return curve(sections[std::max(0,i-1)][j],sections[i][j],
              sections[i+1][j],sections[std::min(n-1,i+2)][j],float(row-i*cuts)/cuts);};
        float a=signedPower(sinf(theta),at(4)),b=signedPower(cosf(theta),at(4));
        float z=mix(at(2),at(3),.5f+.5f*b);
        return V{a*at(1)*(1.023f-.029f*b),at(0),z-1.42f*sq(a)*ramp(-.11f,1.f,b)};
    },[](int){return M::Wing;},-1);
}

// Short two-position bat, set in a fixed plated collar on the far right.
// Pose 0 leans left (Fat), 1 right (Bright). The lever tip is a flat-ended
// cylinder. The cylindrical thread and mounting nut never pivot with it.
inline void octaveVoice(Scene& scene,float pose) {
    washer(scene,95,5.51f,M::Steel);
    hexNut(scene,105,6.2f,30.1f,62.2f,M::Nickel,.355f);
    bush(scene,61.65f,10,49.5f,M::Ring);
    bush(scene,60.9f,41,57.3f,M::Polished);
    turned(scene,M::Slot,{{0,27},{51,27},{51,48},{50.5f,53},{48,53.8f},{44,53.7f},{0,48}});
    turned(scene,M::Chrome,{{0,36},{36,36},{40,37},{43,40},{43,48.2f},{42,52.3f},
        {39.6f,55.8f},{36,59},{31,62.17f},{25,65.8f},{17,68.6f},{0,70.5f}});
    const auto pivot=[pose](V p){
        auto v=p.pitch(mix(-.615f,.615f,pose));
        return V{v.y,-v.x,v.z+45.6f};
    };
    lathe(scene,M::Polished,{{0,0},{22,0},{23.2f,11},{23.9f,49.2f},{25.31f,98},
        {26.26f,116.14f},{27.07f,132.98f},{27.53f,138},{28.11f,141.3f},
        {29.21f,145.33f},{30.42f,148.8f},{32.3f,153.3f},{34.54f,156.4f},
        {35.72f,159.1f},{36.68f,162.6f},{36.87f,167.2f},
        {36.76f,194.64f},{36.57f,197.7f},{35.93f,199.65f},{34.71f,201.15f},
        {31.47f,203.5f},{29.6f,204.36f},{28.97f,204.58f},{28,204.28f},{0,204.28f}},plain,pivot);
    lathe(scene,M::Steel,{{0,202},{28.77f,202},{29,204.3f},{28.5f,204.85f},
        {26.2f,205.13f},{21.3f,205.3f},{11,205.56f},{0,205.69f}},plain,pivot);
}

// Pair of period foot switches. Their locknuts stop at different angles.
// The coaxial plunger slides through the guide, never scaling the whole nut.
inline void octaveFoot(Scene& scene,float press,bool right){
    washer(scene,118.5f,6.6f,M::Steel);
    turned(scene,M::Ring,{{78,6.4f},{116.8f,6.4f},{117.46f,6.82f},{117.7f,8.7f},
        {117.16f,10.6f},{116.34f,11.46f},{114.31f,12.58f},{108,12.9f},{91,13.07f},
        {77,12.7f},{78,6.4f}});
    hexNut(scene,111.2f,13.12f,28.2f,74.9f,M::Nickel,right?.157f:.473f);
    bush(scene,73.85f,23,49.2f,M::Ring);
    bush(scene,74.2f,45,56,M::Chrome);
    bush(scene,73.98f,52,68.7f,M::Polished);
    turned(scene,M::Slot,{{0,42},{65.1f,42},{65,58},{63.45f,64.4f},{0,64}});
    const float z=145.3f-64.f*press;
    turned(scene,M::Chrome,{{0,35},{55,35},{56.55f,36.8f},{57.25f,40.9f},{57.55f,z-12.14f},
        {58.36f,z-11.18f},{60.24f,z-9.83f},{61.35f,z-8.72f},{61.9f,z-6.49f},
        {61.72f,z-5.06f},{61.06f,z-3.68f},{59.97f,z-2.46f},{58.3f,z-1.02f},
        {56.82f,z-.15f},{56.06f,z+.02f},{55,z-.6f},{0,z-.6f}});
    turned(scene,M::Steel,{{0,z-1},{55,z-1},{56.75f,z-.36f},{56.4f,z+.12f},
        {55.32f,z+.34f},{53,z+.5f},{39,z+.62f},{23,z+.79f},{0,z+.91f}});
}
} // namespace studio

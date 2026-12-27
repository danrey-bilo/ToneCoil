#pragma once
namespace studio {
// Shimmer K15P. The moving mark lives on the face, inside the moulding
// groove. The underside is solid, with no tab or painted panel texture.
inline void shimmerKnob(Scene& scene){
    turned(scene,M::Mould,{{0,1.3f},{85.3f,1.3f},{88.8f,1.75f},{90.9f,3.13f},
        {92.26f,5.17f},{92.6f,7.32f},{92.55f,13.4f},{91.17f,65.6f},{90.1f,99.5f},
        {89.74f,104.8f},{89.24f,106.7f},{88.55f,108.18f},{87.58f,109.64f},
        {86.35f,110.81f},{84.72f,111.76f},{82.96f,112.32f},{81.3f,112.6f},
        {80.1f,112.64f},{79.41f,112.36f},{78.96f,111.65f},{78.8f,110.38f},
        {78.45f,109.74f},{77.74f,109.74f},{77.28f,110.51f},{77.09f,111.77f},
        {76.67f,112.34f},{75.93f,112.7f},{74.86f,112.8f},{69.5f,112.9f},
        {53.f,113.18f},{37.f,113.48f},{19.5f,113.67f},{0,113.74f}});
}

// Short projecting momentary, with a large satin end and a shallow
// annular step. The cover nut and grooved barrel stay put in all poses.
inline void shimmerFoot(Scene& scene,float press,bool right){
    washer(scene,112.3f,7.9f,M::Steel);
    turned(scene,M::Ring,{{78,7.9f},{111,7.9f},{112,8.52f},{112.1f,9.3f},
        {111.62f,10.43f},{110.3f,11.31f},{108.42f,11.71f},{106,11.85f},
        {92,12.12f},{78,11.82f},{78,7.9f}});
    hexNut(scene,119.9f,12.4f,25.2f,85.6f,M::Nickel,right?.57f:.493f);
    bush(scene,85.12f,19,46.94f,M::Ring);
    bush(scene,84.8f,43.72f,55.3f,M::Polished);
    turned(scene,M::Slot,{{0,42},{76.1f,42},{76,50},{71.41f,53},{0,53}});
    const float z=126.4f-56.5f*press;
    turned(scene,M::Chrome,{{0,19},{66.5f,19},{68.9f,21.8f},{69.46f,23.72f},
        {69.82f,z-12.72f},{71.31f,z-11.58f},{72.37f,z-9.78f},{72.87f,z-7.86f},
        {72.89f,z-5.67f},{72.43f,z-3.74f},{71.41f,z-2.37f},{70.16f,z-1.42f},
        {68.7f,z-.91f},{67.22f,z-.85f},{66.4f,z-1.6f},{0,z-1.62f}});
    turned(scene,M::Steel,{{0,z-2.61f},{65.99f,z-2.61f},{66.9f,z-1.97f},{66.41f,z-.46f},
        {65.4f,z+.31f},{63,z+.5f},{47,z+.62f},{23,z+.79f},{0,z+.91f}});
}
} // namespace studio

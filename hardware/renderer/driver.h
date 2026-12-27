#pragma once
// Four-knob Chandler. A black skirt, lightly fluted tapered grip and thin
// yellow face insert. The 0–5–10 marks belong to the stationary enclosure.
namespace studio {
inline void driverCap(Scene& scene) {
    turned(scene,M::Bakelite,{{0,1.9f},{86,1.9f},{90.2f,2.1f},{91.9f,2.95f},
        {92.7f,4.1f},{92.85f,5.5f},{92.78f,7.3f},{92.4f,11.9f},
        {90.2f,23.5f},{87.7f,32.2f},{85.3f,38.9f},{83.8f,41.7f},
        {82.3f,43.f},{80.8f,43.76f},{78.3f,44.1f},{75.5f,44.16f},
        {73,44.32f},{68,44.5f},{0,44.5f}});
    const auto flute=[](float angle,float){
        const float u=.5f+.5f*cosf(16.f*angle+.236f);
        return (u*u)*(.61f+.39f*u);
    };
    lathe(scene,M::Fluted,{{0,42},{70,42,3.8f},{75.8f,42.5f,4.3f},{75.7f,45.2f,4.4f},
        {75.05f,56,4.6f},{73.8f,73,4.6f},{71.1f,115,4.6f},{69.33f,145.5f,4.46f},
        {68.92f,149.02f,3.96f},{68.24f,151.2f,3.02f},{67.52f,152.4f,2.5f},
        {66.7f,153.4f,1.27f},{65.3f,154.02f,.41f},{64.1f,154.25f},
        {63.54f,154.16f},{63.02f,153.32f},{62.9f,152.5f},{0,152.5f}},flute,unchanged,448);
    turned(scene,M::Amber,{{0,152.4f},{61.8f,152.4f},{63.15f,152.62f},{63.64f,153.58f},
        {63.53f,154.41f},{62.97f,154.96f},{61.53f,155.6f},{60.3f,155.83f},
        {57,156.04f},{53,156.23f},{49,156.36f},{43,156.58f},{34,156.85f},
        {28,156.98f},{21,157.06f},{12,157.13f},{0,157.15f}});
}

// Serrated round lock ring, threaded guide and solid moving piston. The
// washer and the guide stay bolted to the panel throughout the stroke.
inline void driverFoot(Scene& scene,float press) {
    washer(scene,110,4.7f,M::Nickel);
    const auto knurl=[](float t,float){return smooth(.5f-.5f*cosf(t*88));};
    lathe(scene,M::Ring,{{78,4.8f},{106,4.8f},{111,5.2f,2.6f},{115.8f,7.1f,4.9f},
        {117.65f,9.3f,5.5f},{117.75f,22.56f,5.5f},{117.5f,24.74f,5.5f},{116,26.21f,5.35f},
        {113.3f,27.41f,4.77f},{109.4f,28.28f,2.4f},{107,28.56f,.63f},
        {105.47f,28.64f},{102,28.57f},{99.1f,28.12f},{96.75f,27.74f},{91,27.67f},
        {85,27.67f},{81.4f,27.31f},{79.75f,26.87f},{78.51f,26.2f},{77.83f,24.62f},
        {77.8f,7},{78,4.8f}},knurl,unchanged,1056);
    turned(scene,M::Polished,{{72,19},{79,19},{79.9f,24.25f},{80.2f,27.8f},{80.55f,29.3f},
        {79.7f,30.85f},{78.4f,31.7f},{77.65f,32.56f},{78.55f,33.01f},{78.61f,34.48f},
        {77.7f,35.22f},{76.64f,35.71f},{76.51f,36.98f},{76.89f,43.3f},{76.53f,44.7f},
        {75.99f,45.58f},{74.48f,46.24f},{73.19f,46.56f},{69.55f,46.72f},{68.09f,46.45f},
        {67.64f,45.67f},{67.51f,43.6f},{67.3f,20},{72,19}});
    turned(scene,M::Slot,{{0,33},{68,33},{68,35},{67.33f,40.5f},{0,40.5f}});
    const float z=125.f-65.f*press;
    turned(scene,M::Chrome,{{0,29},{62,29},{63.85f,30},{64.1f,43},{64.55f,z-12.5f},
        {65.22f,z-10.12f},{66.57f,z-9.16f},{66.78f,z-5.67f},{66.56f,z-4.1f},
        {66.18f,z-3.23f},{65.65f,z-2.57f},{62.75f,z-.55f},{61.5f,z-.1f},
        {60.88f,z+.08f},{58,z-.21f},{0,z-.21f}});
    turned(scene,M::Steel,{{0,z-.57f},{59.97f,z-.57f},{61.33f,z-.12f},{61.57f,z+.04f},
        {60.22f,z+.18f},{59,z+.23f},{53,z+.26f},{37,z+.39f},{22,z+.45f},{0,z+.49f}});
}
} // namespace studio

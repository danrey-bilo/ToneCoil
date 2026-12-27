#pragma once

namespace studio::jet {
// JCA100H. The shallow circular skirt and the eight finger scallops
// turn together. The crown is continuous, without a press-fit cap.
inline void dial(Scene& scene) {
    turned(scene,M::Mould,{
        {0,2.4f},{87.5f,2.4f},{90.3f,2.6f},{91.9f,3.8f},{92.4f,5.1f},
        {92.4f,8.5f},{92.2f,9.76f},{91.63f,10.93f},{90.65f,11.92f},
        {89.54f,12.58f},{88.2f,12.99f},{86.15f,13.23f},{78.f,13.76f},
        {73,14.4f},{59,16},{0,16}});

    // Narrow, radiused lands between much wider curved flats. The depth
    // washes out gently into the face as the profile turns the shoulder.
    const auto scallop=[](float t,float) {
        float u=.5f-.5f*cosf(8*t);
        return u*(.82f+.15f*u);
    };
    lathe(scene,M::Enamel,{
        {0,10},{72,10,9},{75.5f,11.5f,10.2f},{77.1f,13.4f,10.8f},
        {77.8f,15.2f,11.1f},{77.9f,18.3f,11.2f},{77.55f,28,11.3f},
        {76.95f,44,11.35f},{76.23f,63,11.5f},{76.f,67,11.5f},
        {75.8f,69.2f,11.3f},{75.33f,70.75f,10.9f},{74.44f,72.23f,10.26f},
        {73.08f,73.43f,9.56f},{71.1f,74.55f,8.52f},{68.27f,75.68f,6.91f},
        {64,77.15f,4.79f},{59,78.78f,2.74f},{54,80.25f,1.24f},
        {49,81.55f,.51f},{44,82.72f,.14f},{39,83.76f},{34,84.67f},
        {29,85.44f},{24,86.1f},{19,86.63f},{14,87.02f},{9,87.3f},
        {4,87.46f},{0,87.5f}},scallop,unchanged,384);
}
} // namespace studio::jet

#pragma once

namespace studio::hiwatt {
// DR103. A round spanner nut, a threaded bush and one polished bat.
// The slots are cut through the raised rim. They belong to the fixed
// nut, so both lips can reflect the studio while the bat crosses them.
inline void toggle(Scene& scene,float pose,bool input,bool jet=false) {
    turned(scene,M::Steel,{{0,1},{106,1},{109.4f,1.7f},{110.1f,2.4f},
        {110.1f,4.3f},{109,5.6f},{0,5.8f}},256);
    const Ring cup[]={
        {62,5.2f},{108,5.2f},{110.5f,6},{111.8f,7.5f},{112,9},
        {112,10},{112,13.4f},{111.94f,21.2f},{111.5f,24.9f},
        {110.66f,26.8f},{109.5f,27.73f},{108.33f,28.25f},{106.7f,28.42f},
        {105.15f,28.36f},{103.22f,27.82f},{101.89f,26.64f},
        {100.88f,25.11f},{99.56f,23.54f},{98.5f,22.72f},{96,21.38f},
        {93.3f,20.5f},{89.6f,19.72f},{85.8f,19.15f},{81,18.79f},
        {77.8f,18.77f},{74.5f,19.15f},{71.61f,19.8f},{69.9f,20.3f},
        {68.2f,20.1f},{67.52f,19.35f},{66.7f,17.73f},{66.7f,13.5f},{62,11}
    };
    surface(scene,int(std::size(cup)),512,[&](int i,float theta){
        const auto [r,z,d]=cup[i];
        const float clock=theta+(input?-.572f:.037f);
        const float u=sinf(clock), v=cosf(clock);
        const float slot=ramp(9.2f,6.65f,std::abs(r*sinf(theta)))*ramp(83.f,87.f,r);
        const float relief=slot*std::max(0.f,z-13.4f);
        return V{r*u,r*v,z-relief};
    },[](int){return M::Nickel;});
    // Narrow, slightly rolled mouth of the bushing and its exposed threads.
    turned(scene,M::Ring,{{40,9},{64,9},{64.9f,20.1f},{64.4f,21.43f},
        {61.74f,22.65f},{64.9f,24.22f},{64.9f,25.4f},{62.14f,27.11f},
        {64.9f,28.6f},{64.9f,31.54f},{63.96f,33.3f},{62.48f,34.3f},
        {60.88f,34.81f},{58.15f,34.97f},{53.32f,34.77f},{50.73f,34.49f},
        {48.48f,33.64f},{46.5f,32.11f},{45.3f,29.67f},{44.9f,22},{40,9}},256);
    turned(scene,M::Slot,{{0,10},{49,10},{44,26},{39,27},{0,26}},192);
    turned(scene,M::Polished,{{0,17},{44,17},{43.7f,21.3f},{41.3f,26.4f},
        {37.3f,32},{32.9f,36.4f},{28.1f,40.5f},{22.4f,43.23f},
        {18.2f,44.51f},{12.3f,45.68f},{0,46.55f}},256);

    // The camera is just above the shaft. A small offset to the pitch
    // compensates for this so the two ends of the arc appear symmetrical.
    const float pitch=mix(-.548f,.425f,pose);
    const auto hinge=[=](V p){
        const V q=p.pitch(pitch);
        return V{q.x+(input?.029f:.011f)*q.z,q.y,q.z+26.f};
    };
    if(jet) {
        // JCA100H. Keep the 224-unit cup. The narrower plated bat
        // places its spherical end 198 units from the pivot, so the end
        // projects almost to the washer rim at both mechanical stops.
        lathe(scene,M::Chrome,{{0,-5},{15.8f,-5},{16.2f,9},{16.4f,17},
            {17.1f,19},{17.8f,20.2f},{18.4f,23.5f},{19.5f,43.5f},
            {21.2f,73.4f},{23.5f,112.3f},{26.1f,151.7f},{28.6f,187.6f},
            {29.2f,196.9f},{29.22f,199},{28.9f,202.4f},{28.2f,205.7f},
            {26.5f,210.4f},{23.9f,214.8f},{20.7f,218.7f},{16.8f,222},
            {12.4f,224.5f},{7.6f,226.25f},{3.56f,227.03f},{0,227.23f}},plain,hinge,240);
        return;
    }
    lathe(scene,M::Chrome,{{0,-5},{18,-5},{18.5f,8},{18.97f,16},
        {19.45f,18},{20.5f,19},{21.41f,23.35f},{22.75f,41.23f},
        {24.5f,60.1f},{26.9f,82.6f},{29.4f,104},{32.8f,132.14f},
        {34.74f,148.5f},{34.9f,153.4f},{34.56f,158},{33.92f,161.58f},
        {32.67f,166.4f},{30,171.98f},{26.4f,176.8f},{21.01f,181.6f},
        {15.54f,184.95f},{9.5f,187.32f},{4.24f,188.4f},{0,188.63f}},plain,hinge,240);
}
} // namespace studio::hiwatt

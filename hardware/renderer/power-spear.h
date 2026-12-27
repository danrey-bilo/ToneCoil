#pragma once

namespace studio::powerball {
// ENGL EPK-5. A 32 x 13 mm moulding on a circular boss. At 9.24 units
// per millimetre the boss spans the nominal dial width (384 / 2.08).
inline void dial(Scene& scene) {
    turned(scene,M::Mould,{
        {0,2.4f},{88.8f,2.4f},{90.6f,2.65f},{91.9f,3.8f},{92.4f,5.6f},
        {92.32f,15},{92.05f,41},{91.9f,51},{91.7f,53.42f},{91.15f,54.95f},
        {90.42f,55.99f},{89.47f,56.81f},{88.2f,57.55f},{86,58.36f},{80,59.42f},
        {72,60.65f},{64,61.76f},{56,62.74f},{48,63.58f},{40,64.28f},
        {32,64.86f},{24,65.3f},{16,65.62f},{8,65.82f},{0,65.88f}});

    // Stations measured along the wing from the squared heel to the low
    // nose. Each gives the half width, underside and crown height. The
    // long crest rolls over into a steep ramp carrying the white pointer.
    static constexpr float sections[][4]={
        {-140,0,45,45},{-140,16,20,70},{-140,28,8,82},
        {-139.7f,30.4f,5.8f,84.7f},{-138.84f,32.1f,4.16f,86.96f},
        {-137.4f,33.2f,3.44f,88.62f},{-135.3f,33.76f,3.2f,89.9f},
        {-131,34.2f,3.1f,91.7f},{-124,34.81f,3,94.22f},{-112,35.8f,3,98.33f},
        {-96,37,3,103.3f},{-80,38,3,107.8f},{-64,38.8f,3,111.7f},
        {-48,39.4f,3,115.08f},{-32,39.8f,3,117.91f},{-16,40,3,120.23f},
        {0,39.9f,3,121.8f},{14,39.2f,3,122.4f},{27,38,3,121.83f},
        {38,36.57f,3,119.67f},{48,34.96f,3,115.5f},{57,33.22f,3,109.64f},
        {68,30.84f,3,100.63f},{80,28.12f,3,89.21f},{92,25.28f,3,77.07f},
        {104,22.31f,3,64.41f},{116,19.24f,3,51.25f},{128,16.08f,3,37.83f},
        {140,12.81f,3,24.21f},{148,10.58f,3,15.11f},{152,9.28f,3.26f,10.56f},
        {154,8.17f,3.68f,8.16f},{155.2f,6.6f,4.37f,6.48f},{155.68f,4,5.2f,5.42f},
        {155.7f,0,5.3f,5.3f}
    };
    constexpr int n=int(std::size(sections)),steps=4;
    surface(scene,(n-1)*steps+1,160,[&](int row,float theta) {
        const int i=std::min(n-2,row/steps);
        auto value=[&](int k) {
            return curve(sections[std::max(0,i-1)][k],sections[i][k],sections[i+1][k],
                sections[std::min(i+2,n-1)][k],float(row-i*steps)/steps);
        };
        const float y=value(0),w=value(1),bottom=value(2),top=value(3);
        const float a=signedPower(sinf(theta),.255f),b=signedPower(cosf(theta),.255f);
        const float x=a*w*(.981f-.023f*b);
        const float z=mix(bottom,top,.5f+.5f*b)-sq(x)*.00183f*ramp(.3f,1.f,b)*ramp(4,17,top-bottom);
        return V{x,y,z};
    },[](int){return M::Enamel;},-1);
}
} // namespace studio::powerball

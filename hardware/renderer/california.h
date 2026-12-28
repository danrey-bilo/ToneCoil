#pragma once

// 408660. The centre of rotation is the spindle rather than the centre
// of the projected silhouette. Dimensions are in the hardware capture grid.
namespace studio::california {
constexpr float tilt = .07485f;

inline void dial(Scene& scene) {
    turned(scene,M::Pearl,{
        {0,2.4f},{65,2.4f},{69.5f,3.3f},{71.6f,4.4f},{75,5.1f},
        {77.8f,6.6f},{79.6f,8.7f},{80,11.2f},{80,13.4f},
        {79.7f,15.2f},{79.72f,16.3f},{80,17.4f},{80,21.2f},
        {79.75f,24.3f},{78.9f,29.3f},{76.6f,35.8f},{72.2f,43.8f},
        {65.7f,51.2f},{58.3f,57.2f},{51.9f,61.1f},{47.2f,62.93f},
        {45.8f,63.9f},{45.3f,65.6f},{45.1f,81.7f},{44.8f,83.5f},
        {43.9f,85.1f},{42.4f,86.2f},{40.3f,86.7f},{35,87.2f},{17,87.5f},{0,87.7f}
    });

    // Long straight heel, curved underside of the tip, narrow black stripe
    // laid into a lightly crowned top. Ring order starts at the heel.
    static constexpr float sections[][5]={
      // axis   half-width   underside   top    edge profile
        {-116,    0,          68,        72,   .84f},
        {-115.8f,21,          44,        96,   .71f},
        {-115,   27,          35,       111,   .46f},
        {-113.4f,30,          29,       115,   .30f},
        {-111,   31.7f,       25,       117,   .218f},
        {-107,   32,          23.7f,    118,   .185f},
        {-101,   31.3f,       23.4f,    118,   .177f},
        { -77,   28,          23.9f,    118.1f,.188f},
        { -45,   23,          25.7f,    118.5f,.186f},
        { -14,   18.4f,       27,       118.7f,.186f},
        {   8,   16.3f,       27,       118.6f,.197f},
        {  45,   14.35f,      28.1f,    117,   .201f},
        {  71,   13,          32,       113,   .217f},
        {  94,   11.7f,       36.1f,    106.3f,.236f},
        { 104,   11,          40,       101.7f,.248f},
        { 110,   10.4f,       45,        98.2f,.278f},
        { 114,    9.4f,       52.3f,     95,   .385f},
        { 116,    7.7f,       61.2f,     92,   .442f},
        { 117,    5,          74,        88,   .574f},
        { 117.3f, 0,          81,        81,   .91f}
    };
    constexpr int n=int(std::size(sections)), slices=6;
    surface(scene,(n-1)*slices+1,192,[&](int row,float theta){
        const int i=std::min(n-2,row/slices);
        auto at=[&](int k){
            return curve(sections[std::max(0,i-1)][k],sections[i][k],sections[i+1][k],
                         sections[std::min(n-1,i+2)][k],float(row-i*slices)/slices);
        };
        // Linear samples on the broad faces, including a sample at the axis.
        const float u=sinf(theta), v=cosf(theta), e=at(4);
        const float a=std::abs(u)<.00001f?0.f:signedPower(u,e);
        const float b=std::abs(v)<.00001f?0.f:signedPower(v,e);
        const float x=a*at(1)*(1.03f-.094f*b);
        const float crown=1.53f*sq(a)*ramp(.3f,1.f,b);
        return V{x,at(0),mix(at(2),at(3),.5f+.5f*b)-crown};
    },[](int){return M::Wing;},-1);
}
} // namespace studio::california

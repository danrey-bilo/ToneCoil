#pragma once

// MESA 408640. Cut two flats out of a turned phenolic blank. The side
// relief blends into the skirt and follows the original circular nose.
namespace studio::tripleCrown {
constexpr float tilt=.111f;

struct Section { float radius,halfWidth,z; };

inline void dial(Scene& scene){
    turned(scene,M::Bakelite,{{0,2},{72,2},{84,2.38f},{87,3.8f},{87,8},{0,10}});
    static constexpr Section profile[]={
        {0,0,4},{85,85,4},{88,88,4.2f},{89.67f,90,4.94f},{90.71f,92,6.14f},
        {91.14f,92,7.53f},{91.17f,92,10.8f},{91.05f,92,18.86f},
        {90.92f,92,22.64f},{90.81f,91,24.5f},{90.66f,89.3f,26.42f},
        {90.53f,86.8f,27.7f},{90.33f,83.37f,28.44f},{90.24f,79.8f,28.94f},
        {90.21f,71,29.3f},{90.17f,63,29.72f},{90.08f,57,30.74f},
        {90,52,32.36f},{89.9f,48.15f,34.9f},{89.69f,45.5f,38.3f},
        {89.47f,43.72f,42.5f},{89.23f,42.87f,48},{88.87f,42.35f,55},
        {87.36f,40.31f,93},{86.16f,38.6f,124},{85.96f,38.32f,133},
        {85.74f,38.11f,139.5f},{85.47f,37.88f,141.55f},{85.09f,37.36f,142.54f},
        {84.44f,36.64f,143.32f},{83.55f,35.63f,143.95f},{81.85f,34.4f,144.23f},
        {79.7f,32.4f,144.39f},{70,28.47f,144.62f},{59,24,144.82f},
        {45,18.29f,145.01f},{28,11.38f,145.26f},{11,4.47f,145.32f},{0,0,145.34f}
    };
    // A tangent blend prevents the long bright streak that a hard Boolean
    // intersection leaves where the two flats meet the ends of the bar.
    surface(scene,int(sizeof(profile)/sizeof(Section)),648,[](int i,float t){
        const auto [r,w,z]=profile[i];
        const float side=std::abs(std::sin(t));
        const float limit=w/std::max(.0001f,side);
        const float radius=std::max(.01f,std::min(r,limit)-
            1.77f*ramp(18,30,z)*ramp(4,42,r)*sq(saturate(1-std::abs(r-limit)/7.08f)));
        // Give the front the same crown across both flats and ends.
        const float face=z>144.31f ? 145.01f-.63f*sq(radius/84.f) : z;
        return V{radius*std::sin(t),radius*std::cos(t),face};
    },[](int){return M::Enamel;});
}

// Tall rectangular reflectors. A thin return on the far shoulder separates
// the gloss of the edge from the broader satin reflection across the face.
inline V reflection(V sky,V dir,V p){
    const float x=dir.x+.059f*dir.y;
    const float y=dir.y+.039f*dir.x;
    const float strip=lobef((x+.071f)/.021f)*ramp(-.17f,.17f,y)*ramp(.44f,.14f,y);
    const float soft=lobef((x+.177f)/.127f)*lobef((y-.152f)/.255f);
    const float window=lobef((x-.125f)/.043f)*lobef((y-.052f)/.288f);
    const float floor=lobef((x+.19f)/.373f)*lobef((y+.25f)/.077f);
    const float top=ramp(.651f,.99f,dir.z);
    const float split=lobef((dir.y-.515f)/.08f)*lobef((dir.x+.73f)/.211f);
    const float gloss=ramp(5,35,p.z);
    return sky*.766f+V{.94f,.971f,1.046f}*(top*(strip*1.52f+soft*2.15f+window*1.34f+floor*.701f)+split*gloss*2.11f);
}
} // namespace studio::tripleCrown

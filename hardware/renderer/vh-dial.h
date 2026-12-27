#pragma once

namespace studio::vh4 {
// Silver VH4 head, Diezel Product_Details_VH4_00000 through 00003.
// The black grip is a round hub with two opposed tapered wings. Its
// sides run tangent to the hub and terminate on a short circular arc.
constexpr float tilt=.18f, pivot=32.f;
inline float contour(float x,float y) {
    const float hub=54.7f;
    if(y<.36f)return hub;
    const float side=hub/(x*.9329523f+y*.36f);
    // Round the four longitudinal edges without rounding off the flats.
    const float lip=85.6f;
    const float cut=std::max(0.f,3.8f-std::abs(side-lip));
    return std::min(side,lip)-cut*cut/15.2f;
}

inline void dial(Scene& scene){
    turned(scene,M::Mould,{{0,2},{88,2},{90.6f,2.4f},{91.9f,3.54f},{92.32f,5.1f},
        {92.29f,7.3f},{92.1f,18},{91.77f,32},{91.5f,37},{91.17f,38.2f},
        {90.4f,38.98f},{89.5f,39.3f},{84,39.52f},{72,39.81f},{60,40},{0,40}});

    // At the counterbore the non-circular outer profile blends into
    // concentric rings. The lip rolls down into the black socket well.
    static constexpr Ring section[]={
        {0,37,1},{.2f,40,1},{.4f,42,1},{.28f,64,1},{-.04f,94,1},
        {-.46f,130,1},{-.73f,151,1},{-.78f,152.6f,1},{-1.04f,153.6f,1},
        {-1.65f,154.38f,1},{-2.27f,154.91f,1},{-3.1f,155.31f,1},
        {-4.25f,155.51f,1},{-5.67f,155.65f,1},{48,155.74f},{46.2f,155.83f},
        {45.8f,155.79f},{45.1f,155.47f},{44.27f,154.7f},{43.1f,153.27f},
        {42.6f,152.14f},{42.46f,151.2f},{42.32f,133},{42,131},{41,130},{29,130}
    };
    surface(scene,int(std::size(section)),576,[](int row,float t){
        const auto [r,z,wing]=section[row];
        const float x=sinf(t),y=cosf(t);
        const float a=r+wing*contour(std::abs(x),std::abs(y));
        return V{a*x,a*y,z-.00062f*sq(a*x)*ramp(140,153,z)-.00024f*sq(a*y)*ramp(140,153,z)};
    },[](int){return M::Enamel;});

    // Recessed socket head. The drive is broached six-sided all the
    // way down, with a circular entry bevel catching the key light.
    static constexpr Ring screw[]={
        {0,129},{31,129},{32.6f,131},{32.66f,144},{32.55f,146},
        {32.24f,147.2f},{31.75f,148.14f},{30.8f,149.11f},{29.9f,149.65f},
        {28.9f,149.84f},{24,150.04f},{20,150.06f},{18.64f,149.94f},
        {17.6f,149.6f},{16.7f,149.1f,.24f},{15.25f,148.1f,.74f},
        {14.55f,147.3f,1},{14.31f,146,1},{14.2f,130.3f,1},
        {13.7f,129.7f,1},{12.3f,129.4f,.91f},{0,129.3f}
    };
    surface(scene,int(std::size(screw)),300,[](int row,float t) {
        const auto [r,z,hex]=screw[row];
        const float a=r*mix(1.f,1.f/cosf(std::remainder(t,tau/6)),hex);
        const float u=t+.1885f;
        return V{a*sinf(u),a*cosf(u),z};
    },[](int){return M::Nickel;});
}

inline V reflection(V incident,V dir,V pos){
    // The front reflects the upper left diffuser. The glossy side walls
    // catch both the satin faceplate and its horizontal black strips.
    const float plate=ramp(.12f,-.79f,dir.z);
    const float window=lobef((dir.x+.12f)/.157f)*lobef((dir.y-.251f+.29f*dir.x)/.126f);
    const float strip=lobef((dir.x+.11f)/.129f)*lobef((dir.y-.255f+.38f*dir.x)/.043f);
    const float p=pos.y+dir.y*pos.z;
    const float rail=ramp(34,48,std::abs(p));
    const float side=.091f*lobef((dir.x+.144f)/.095f)+.079f*lobef((dir.x-.107f)/.081f);
    // Narrow horizontal light card reflected in the four long flats.
    // Its position is fixed to the chassis, while both its width and
    // foreshortening vary with the direction of the reflected ray.
    const float edge=pos.z+.31f*pos.x+19.f*dir.x;
    const float card=ramp(72,85,edge)*ramp(146,134,edge);
    const float lobe=lobef((dir.x+.132f)/.115f)+.52f*lobef((dir.x-.138f)/.063f);
    const float wall=.17f*card*(.26f+lobe)*ramp(38,63,pos.z);
    return incident*(.8f-.69f*plate)
        +V{.921f,.963f,1.05f}*((2.55f*window+1.83f*strip)*ramp(.42f,.83f,dir.z))
        +V{.96f,.935f,.92f}*(plate*(.006f+(.031f+side)*rail*ramp(18,73,pos.z)))
        +V{.93f,.968f,1.04f}*(wall*plate);
}
} // namespace studio::vh4

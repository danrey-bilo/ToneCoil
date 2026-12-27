#pragma once

namespace studio::powerball {
// The E645 lamp is a separate, switched layer. This model describes the
// unpowered amber lens, including the prism texture behind its clear face.
constexpr V fulcrum{0,0,12.5f};
inline float tilt(float pose) { return (pose-.5f)*.535f; }

inline void rocker(Scene& scene,float pose) {
    // Same axle, outline dimensions and stops as v3-power, with a tighter
    // radius at the corners and an inner shoulder around the clear window.
    std::vector<Ring> section={{0,-13},{.87f,-13},{.992f,-8},{1,0},{1,19},
        {1,36},{.999f,38.9f},{.996f,41.4f},{.99f,43},{.979f,44.38f},
        {.966f,45.22f},{.948f,45.82f},{.923f,46.05f}};
    for(int k=100;k>=0;k--)section.push_back({.00915f*k,46.08f});
    surface(scene,int(section.size()),256,[&](int i,float t){
        const auto [r,z,d]=section[i];
        const float u=sinf(t),v=cosf(t);
        const float f=r*std::pow(std::pow(u,16.f)+std::pow(v,16.f),-.0625f);
        const float x=u*f,y=v*f;
        // Keep the lip clear of the bezel. The deeper middle keeps the
        // strip on the front surface during the last degrees of tilt.
        const float bow=22.3f*sq(y)+1.4f*sq(sq(y))-5.1f-3.72f*sq(x);
        const V p{85.1f*x,120.6f*y,z+bow*ramp(-7,37,z)};
        return (p-fulcrum).pitch(tilt(pose))+fulcrum;
    },[](int){return M::Mould;});
}

inline V resin(V position,V normal,float angle){
    const V p=(position-fulcrum).pitch(-angle)+fulcrum;
    const V n=normal.pitch(-angle);
    // Refract the view ray at the smooth outside, then sample the ribbed
    // back surface in the moving lens's own coordinates. Thick edges and
    // folded ends transmit less of the reflector's amber return.
    const V incident=(-up).pitch(-angle);
    constexpr float eta=1.f/1.49f;
    const float cosI=saturate(-incident.dot(n));
    const float cosT=sqrtf(1-sq(eta)*(1-sq(cosI)));
    const V ray=incident*eta+n*(eta*cosI-cosT);
    const V q=p+ray*(11.7f/cosT);
    const float x=std::abs(q.x),y=std::abs(q.y);
    const float aperture=ramp(77,66,x)*ramp(111,96,y);
    const float cross=.5f+.5f*cosf(.641f*q.y);
    const float phase=tau*q.x/8.17f+.13f*sinf(.079f*q.y);
    const float prism=.5f+.5f*cosf(phase);
    const float bright=sq(sq(prism))*(.79f+.21f*cross);
    const float facet=.66f+.18f*prism+.09f*cross+.4f*bright;
    const float pool=lobef(q.x/52.f)*lobef((q.y+17.f)/72.f);
    const float edge=lobef((x-71.f)/1.9f)+lobef((y-102.f)/2.45f);
    const float seam=lobef((x-75.f)/2.53f)+lobef((y-106.f)/2.85f);
    const float mould=ramp(.12f,.88f,n.z);
    const float returnLight=(.66f+.34f*ramp(-91,103,q.y))*(.79f+.21f*cosI);
    const float rails=lobef((x-55.f)/4.3f)+.67f*lobef((x-47.f)/3.2f);
    const float lens=lobef((q.y+17.f)/58.f)*lobef(q.x/29.f);
    V color=V{.42f,.051f,.0016f}*(.76f+.06f*noise(q.x*.026f,q.y*.043f));
    color+=V{.74f,.154f,.0028f}*(aperture*facet*(.57f+.38f*pool-.18f*rails));
    color+=V{.17f,.067f,.002f}*lens;
    color+=V{.35f,.131f,.003f}*(edge+.79f*ramp(64,109,p.y));
    return color*((.4f+.6f*mould)*returnLight*(1-.35f*seam));
}

inline V reflection(V sky,V dir,V n) {
    // A broad softbox and its thin leading edge travel together across
    // the concave face. Avoid a second flash at the centre of the stroke.
    const float t=dir.y+.08f*dir.x+.037f;
    const float broad=lobef(t/.152f);
    const float strip=lobef((t-.05f)/.037f);
    const float width=.36f+.64f*lobef((dir.x+.034f)/.151f);
    const float glint=(4.13f*broad+7.61f*strip)*width*ramp(.68f,.9f,n.z);
    return sky*.63f+V{1.f,.951f,.76f}*glint;
}
} // namespace studio::powerball

#pragma once
#include "models.h"
namespace studio {
// Reflectance and area-light calculations below are in linear light.
constexpr V key=V{-.506f,.609f,.61f}, fill=V{.874f,.246f,.418f}, rim=V{-.38f,-.864f,.33f};
constexpr V tungsten{1.05f,.98f,.90f}, sky{.92f,.975f,1.08f};
struct Orientation {
    float c, s;
    explicit Orientation(float degrees):c(cosf(degrees*rad)),s(sinf(degrees*rad)) {}
    V operator()(V v) const { return v.turn(c,s); }
};

struct BoxLight {
    V normal, dx, dy, color;
    float w,h,blur;
    BoxLight(V direction, V along, float a, float b, V power,float softness)
        :normal(direction.normalized()),dx(along.cross(normal).normalized()),
        dy(normal.cross(dx)),color(power),w(a),h(b),blur(softness) {}
    V sample(V direction,float roughness) const {
        float z=direction.dot(normal);
        if(z<.22f) return {};
        float u=direction.dot(dx)/z, v=direction.dot(dy)/z;
        float diffusion=blur+roughness*(1.1f+.85f*(1.f-z));
        float a=ramp(-diffusion,diffusion,w-std::abs(u));
        float b=ramp(-diffusion,diffusion,h-std::abs(v));
        float roll=1.f/(1.f+sq(roughness/w)+sq(roughness/h));
        return color * (roll*a*b*(1-.23f*std::clamp(u/w,-1.f,1.f))*(1+.11f*v/h));
    }
};
// A broad silk and rectangular flag on the left, right-hand strip lights,
// a warm worktop, and a long dim rear light. These remain world-aligned.
inline V studioSky(V d,float rough,float metalness) {
    static const BoxLight boxes[]={
        {key,{-.55f,.81f,0},.445f,.144f,{12.6f,12.85f,14.f},.034f},
        {{-.52f,.59f,.61f},{-.55f,.81f,0},.24f,.096f,{19.6f,19.5f,19.3f},.068f},
        {{-.62f,.70f,.35f},{-.59f,.8f,0},.63f,.036f,{3.7f,3.8f,4.2f},.035f},
        {{-.79f,.24f,.52f},{.16f,1,.05f},.037f,.43f,{6.4f,6.6f,6.9f},.02f},
        {{-.57f,.73f,.11f},{-.61f,.80f,.05f},.86f,.047f,{4.15f,4.24f,4.29f},.025f},
        {{-.155f,.29f,.95f},{-.67f,.8f,0},.58f,.092f,{.59f,.59f,.63f},.066f},
        {{.71f,.54f,.41f},{-.53f,1,0},.198f,.64f,{1.14f,1.13f,1.1f},.065f},
        {{.90f,.14f,.38f},{0,1,.12f},.051f,.585f,{5.48f,5.32f,5.19f},.025f},
        {{.792f,-.43f,.39f},{.04f,1,0},.144f,.177f,{.52f,.52f,.51f},.05f},
        {{-.42f,-.87f,.24f},{.1f,-.7f,.73f},.77f,.078f,{2.36f,2.05f,1.94f},.046f},
        {{-.94f,-.28f,.08f},{-.21f,1,.53f},.059f,.45f,{1.23f,1.14f,1.08f},.07f},
        {{.44f,-.86f,-.17f},{.21f,-.7f,.77f},.49f,.081f,{.64f,.58f,.52f},.071f}
    };
    float horizon=ramp(-.63f,.12f,d.z);
    float bright=std::max(0.f,d.dot(key));
    float warm=std::max(0.f,d.dot(fill));
    V light=mix(V{.037f,.029f,.022f},V{.009f,.0095f,.011f},horizon);
    light+=sky*(sq(sq(bright))*(.084f+.35f*rough));
    light+=tungsten*(sq(sq(warm))*.033f);
    light+=white*(.025f*lobef((d.z+.08f)/.23f));
    for(auto& card:boxes) light+=card.sample(d,rough);
    if(metalness>0) {
        float curtain=(.26f+.36f*ramp(-.2f,.3f,d.y)+.17f*lobef((d.x+.35f)/.2f));
        curtain*=.12f+.88f*ramp(.125f,.29f,std::abs(d.x+.12f));
        float bounce=.11f+.45f*lobef((d.x-.27f)/.15f)+.53f*lobef((d.y+.27f)/.17f);
        light+=mix(tungsten*bounce,sky*curtain,horizon)*metalness;
    }
    return light;
}

inline float grainField(V p) {
    return noise(p.x*3.1f,p.y*3.1f)+.6f*noise(p.x*1.17f,p.y*1.17f)+.26f*noise(p.x*.3f,p.y*.3f);
}
struct Surface {
    V position, normal, direction, pigment, spec=white;
    float rough=.09f, variance=0.f, metal=0, ao=1.f, polish=0.f, lathe=0.f, gloss=1.f, occluded=0;
    V covered{}, ink{};
    bool inlay=false,hiBat=false,jet=false,powerSpear=false,powerAmber=false,powerKey=false,vhDial=false,jcDial=false,markV=false,witness=false,tcKnob=false,california=false;
    float slope=0.f, travel=0.f, keyAccess=1.f, silk=0.f, grip=0.f;
    bool anodised=false,jvmPower=false,channelKey=false,pointer=false,pvPower=false,bar=false,v3Stem=false,v3Slide=false;
    bool actuator=false,shimmer=false,octave=false,rightOctave=false,blackPanel=false,driver=false,compact=false,ochre=false,graphite=false,eqRing=false,dist=false;
    float inkVisibility=1.f;
    float tsOffset=0, tsLean=0;
};
inline void paint(Surface& s, Model model,Material material,V stock) {
    V p=green::upper(model)?green::facing(s.position,true,true):s.position;
    if(mesa30::upper(model))p=(s.position-mesa30::origin).pitch(-mesa30::incline)+mesa30::pivot;
    float r=radius(p), grain=grainField(model==Model::CompactDist?p+V{38.f,64.7f,0}:p);
    float u=std::abs(p.x), v=p.y;
    if(model==Model::OctaveUp || model==Model::ShimmerBypass)grain=grainField(p+V{-44.09f,16.98f,0});
    float inset=-100.f;
    float rough=.09f, wave=.004f, metal=0, groove=0, polish=0, gloss=1;
    V base{.003f,.0028f,.00285f},tint=white;
    bool blackInk=false;
    switch(material) {
        case M::Mould:
            base={.009f,.0091f,.0095f}; rough=.156f; wave=.013f; gloss=.60f;
            base=base*(1+.11f*noise(p.x*.62f,p.y*.62f)); break;
        case M::Ruby: {
            // Narrow prismatic ribs on the inside of a red moulding.
            if(model==Model::KeyGlass) {
                rough=.054f; gloss=.96f;
                base={.233f,.0047f,.003f}; wave=.002f; break;
            }
            const float flute=.5f+.5f*cosf(.819f*p.x);
            const float edge=1-.6f*ramp(68,86,u);
            base=V{.274f,.0062f,.0033f}*((1-.26f*flute)*edge);
            base+=V{.097f,.007f,.003f}*lobef((flute-.92f)/.075f);
            rough=.068f; wave=.0051f; gloss=.83f;
            tint={1.0f,.857f,.78f}; break;
        }
        case M::Bakelite:
            rough=.055f; wave=.015f; gloss=.91f;
            if((model==Model::Alloy||model==Model::Bronze||model==Model::Ebony) && p.z>7)
                inset=std::min(v-68.f,6.45f-u);
            break;
        case M::Wing:
            rough=.042f; wave=.007f;
            inset=std::min({v-7.f,116.f-v,4.65f*(1.f-.91f*sq(ramp(77.f,120.f,v)))-u});
            break;
        case M::Rubber:
            base={.017f,.0169f,.0176f}; rough=.225f; gloss=.43f; wave=.028f;
            inset=std::min(v-7.f,6.15f-u); break;
        case M::Carbon:
            base={.0097f,.0095f,.0094f}; rough=.158f; gloss=.5f; wave=.018f;
            inset=std::min(v-7.f,6.15f-u);break;
        case M::Fluted:
            base={.0123f,.0123f,.0139f}; rough=.111f; gloss=.76f; wave=.018f;
            if(model==Model::Alloy||model==Model::Bronze)inset=std::min(v-51.2f,6.45f-u);
            if(model==Model::Ebony)inset=std::min(v-7.f,6.15f-u);
            break;
        case M::Amber:
            base={.834f,.456f,.013f}; rough=.069f; wave=.0078f;
            s.slope=.305f;
            inset=std::min(v-6.f,5.75f-u); blackInk=true; break;
        case M::Copper:
            metal=1; rough=.112f; groove=.97f; wave=.002f;
            tint={1.07f,.633f,.219f}; break;
        case M::Enamel:
            base={.0045f,.0043f,.0048f}; rough=.078f; wave=.011f; gloss=.95f;
            s.slope=.24f; break;
        case M::Pearl:
            base={.764f,.646f,.427f}; rough=.079f; wave=.007f;
            s.slope=.17f; break;
        case M::Slate:
            base={.017f,.018f,.019f}; rough=.155f; wave=.008f;
            metal=.42f; groove=.75f; gloss=.59f; tint={.327f,.333f,.349f};
            if(model==Model::Ocean) tint={.314f,.409f,.433f};
            break;
        case M::Silver: case M::Brass:
            metal=1; rough=.127f; groove=1; wave=.002f;
            tint=material==M::Silver?V{.91f,.92f,.94f}:V{1.f,.784f,.524f};break;
        case M::Gunmetal:
            metal=.56f; rough=.112f; wave=.013f; tint={.45f,.46f,.49f};
            gloss=.51f; groove=(p.z>102)?1.f:.05f;
            if(p.z>102)inset=std::min(v-9.f,5.25f-u);
            break;
        case M::Steel:
            metal=1; rough=.079f; wave=.006f; tint=V{.735f,.751f,.78f};
            groove=model==Model::Foot?1.f:0.f;
            if(model==Model::DriverFoot){
                tint={.84f,.811f,.777f}; groove=.9f;
                s.travel=ramp(43.f,125.f,p.z);
            }
            if(model==Model::Foot){
                tint={.657f,.584f,.529f};
                s.travel=ramp(41.f,86.f,p.z);
            }
            break;
        case M::Polished: case M::Chrome: case M::Nickel: case M::Ring:
            metal=1; rough=material==M::Polished?.061f:.098f; wave=.013f;
            tint=material==M::Nickel?V{.755f,.667f,.534f}:V{.769f,.734f,.693f};
            if(material==M::Ring)tint={.794f,.694f,.566f};
            if(material==M::Nickel||material==M::Ring){
                float patina=noise(p.x*.229f,p.y*.16f)+.6f*noise(p.x*.07f,p.y*.04f);
                base=V{.029f,.022f,.016f}*(1+patina*.34f);
                tint=tint*(1.f+.175f*grain+.117f*patina);
                wave=p.z<43?.029f:.011f;
                rough=p.z<43?.143f:.109f;
            }
            break;
        case M::Gasket:
            base={.007f,.006f,.005f};rough=.275f;gloss=.23f;wave=.025f;break;
        case M::Slot:
            base={.00055f,.00043f,.00032f};rough=.5f;gloss=.013f;wave=.03f;break;
        case M::Sleeve:
            rough=.086f; wave=.007f; gloss=.68f;
            // Keep the black moulding legible at its actual 6–10 px width.
            // A slightly broader softbox highlight survives downsampling.
            if(model==Model::Mini) {
                rough=.108f; gloss=1.04f;
                base={.0043f,.0041f,.0041f};
            }
            break;
        case M::Ivory:
            base={.831f,.797f,.709f};rough=.102f;wave=.008f;s.slope=.09f;break;
        case M::Frame:
            base={.043f,.046f,.041f};rough=.161f;wave=.018f;metal=.22f;gloss=.51f;break;
        case M::Felt:{
            float t=atan2f(p.x,p.y);
            float seam=ramp(.004f,.007f,std::abs(std::remainder(t,tau/4)));
            base=V{.137f,.106f,.074f}*(seam*(1+.47f*grain+.21f*noise(p.x*.27f,p.y*.16f)));
            rough=.48f;wave=.13f;gloss=.11f;
            break;
        }
        case M::Surround:
            base={.012f,.011f,.0095f};rough=.24f;wave=.029f;gloss=.21f;break;
        case M::Paper:
            base=V{.044f,.039f,.034f}*(1+.29f*grain+.13f*noise(p.x*.2f,p.y*.16f));
            if(model==Model::Silver12 || model==Model::Heavy12)base=base*V{.56f,.62f,.72f};
            if(model==Model::Weber8)base=base*V{1.45f,1.32f,1.26f};
            rough=.45f;wave=.081f;gloss=.077f;break;
        case M::DustCap:
            if(model==Model::Silver12){
                base={.348f,.335f,.311f};
                tint={.848f,.852f,.868f};
                rough=.195f; metal=.78f; wave=.007f; gloss=.69f;
                break;
            }
            base=V{.021f,.02f,.0176f}*(1+.33f*sinf(p.x*4.2f)*sinf(p.y*4.2f));
            rough=.38f;wave=.068f;gloss=.13f;break;
        default: break;
    }
    if(green::exists(model)){
        const V uv=p+stock;
        grain=grainField(uv);
        const float irregular=noise(uv.x*.137f,uv.y*.109f);
        const float mote=noise(uv.x*1.41f,uv.y*1.348f);
        const float linen=sinf(uv.x*5.737f+.233f*irregular)*sinf(uv.y*5.69f+.18f*grain);
        const float paper=1.f+.122f*grain+.033f*irregular+.033f*mote;
        const float soaked=ramp(114.9f,122.25f,r+.44f*mote+.32f*irregular);
        const V pulp{.0466f,.0454f,.049f},felt{.0117f,.0112f,.0135f};
        if(material==M::Frame){
            base=V{.55f,.439f,.289f}*paper;
            rough=.249f;gloss=.74f;metal=.491f;wave=.021f;
        }else if(material==M::Felt){
            const float dx=std::abs(std::remainder(atan2f(p.x,p.y)-tau/8,tau/4))*r;
            const float joints=.3f+.7f*ramp(.19f,.51f,dx);
            const float coarse=noise(uv.x*.83f,uv.y*.88f);
            const float cork=std::clamp(1+.507f*grain+.314f*coarse+.45f*mote,.09f,1.9f);
            base=V{.505f,.318f,.161f}*(joints*cork);
            wave=.183f;rough=.467f;gloss=.131f;
        }else if(material==M::Paper){
            const float fabric=sinf((uv.x-.238f*uv.y)*4.07f+.19f*irregular)*
                sinf((uv.y+.26f*uv.x)*4.06f+.191f*grain+.12f*mote);
            base=mix(pulp,felt,soaked)*(paper+.176f*fabric);
            wave=.029f;rough=.497f-.311f*soaked;gloss=.103f+.321f*soaked;
        }else if(material==M::Surround){
            const float roll=ramp(120.f,126.f,r+.33f*grain);
            base=mix(pulp,felt,soaked)*(paper+.084f*linen);
            wave=.032f+.018f*(1.f-roll);
            rough=.497f-.311f*soaked-.055f*roll+.016f*irregular;
            gloss=.103f+.321f*soaked+.26f*roll;
        }else if(material==M::DustCap){
            const float seam=ramp(25.28f,25.94f,r+.121f*grain+.193f*irregular);
            base=V{.0123f,.0111f,.0139f}*((paper+.31f*linen)*(1.f-.52f*seam));
            wave=.042f-.029f*seam;rough=.325f-.208f*seam;gloss=.215f+.477f*seam;
        }else if(material==M::Bakelite){
            base=V{.0052f,.0047f,.0057f}*paper;
            wave=.038f;rough=.162f;gloss=.772f;
        }
    }
    if(fane::exists(model)){
        const V seed=fane::stock(model),uv=p+seed;
        grain=grainField(uv);
        const float irregular=noise(.132f*uv.x,.144f*uv.y);
        const float mote=noise(uv.x*1.03f,uv.y*1.21f);
        const float fibre=sinf((uv.x-.08f*uv.y)*4.41f+.174f*irregular)*
                          sinf((uv.y+.09f*uv.x)*4.49f+.13f*grain+.117f*mote);
        const float paper=.995f+.152f*grain+.046f*irregular+.115f*mote+.027f*sinf(.19f*seed.x);
        const float coat=ramp(117.6f,124.f,r+.26f*irregular+.323f*mote);
        if(material==M::Frame){
            // The outer shiny rim is exposed zinc. Inboard of the gasket
            // the lip that supports the double roll is covered in black
            // cement. Exposing bare steel here produces a bright hairline.
            if(r<145.f){
                base=V{.0102f,.0095f,.0099f}*paper;
                rough=.394f;gloss=.121f;wave=.047f;
            }else{
                base=V{.388f,.361f,.291f}*paper;
                rough=.225f;gloss=.66f;metal=.59f;wave=.033f;
            }
        }else if(material==M::Felt){
            const float dx=std::abs(std::remainder(atan2f(p.x,p.y)-tau/8,tau/4))*r;
            const float join=.18f+.82f*ramp(.28f,.8f,dx);
            base=V{.023f,.0229f,.0249f}*(join*(paper+.21f*grain+.21f*mote));
            wave=.107f;rough=.481f;gloss=.142f*join;
        }else if(material==M::Paper||material==M::Surround){
            const float shell=ramp(139.76f,141.65f,r+.09f*mote);
            const float roll=coat*(1.f-shell);
            const float hem=1.f+.049f*sinf(9.37f*r+.122f*mote);
            const V pulp{.0422f,.0411f,.043f},seal{.0206f,.0199f,.0198f};
            base=mix(pulp,seal,roll)*(paper+.046f*fibre);
            if(material==M::Surround)base=base*hem;
            rough=.485f-.266f*roll+.016f*irregular;
            wave=.041f+.016f*roll;gloss=.091f+.326f*roll;
        }else if(material==M::DustCap){
            const float lip=ramp(34.84f,35.6f,r+.19f*grain+.25f*irregular);
            base=V{.0128f,.0123f,.0161f}*((paper+.195f*fibre)*(1.f-.58f*lip));
            wave=.054f-.034f*lip;rough=.385f-.231f*lip;gloss=.155f+.435f*lip;
        }else if(material==M::Bakelite){
            base=V{.0039f,.0033f,.0047f}*paper;
            wave=.041f;rough=.19f;gloss=.483f;
        }
    }
    if(model==Model::Ceramic12){
        const V uv=p+stock;
        grain=grainField(uv);
        const float nap=noise(uv.x*.109f,uv.y*.129f);
        const float fibre=sinf(uv.x*2.39f+.19f*nap)*sinf(2.42f*uv.y+.18f*nap);
        const float paper=1.f+.251f*grain+.064f*nap;
        if(material==M::Felt) {
            const float dx=std::abs(std::remainder(atan2f(p.x,p.y)-tau/8,tau/4))*r;
            const float join=.18f+.82f*ramp(.3f,1.18f,dx);
            base=V{.021f,.0205f,.0204f}*((1+.54f*grain+.16f*nap)*join);
            wave=.107f; rough=.491f;gloss=.154f*join;
        } else if(material==M::Paper) {
            base=V{.035f,.0342f,.0347f}*paper;
            wave=.046f;rough=.49f;gloss=.112f;
        } else if(material==M::Surround) {
            base=V{.0119f,.0113f,.011f}*(paper+.063f*fibre);
            wave=.069f;rough=.198f+.022f*nap;gloss=.424f;
        } else if(material==M::DustCap) {
            const float band=ramp(48.5f,49.57f,r+.21f*grain+.18f*nap);
            base=V{.0141f,.0139f,.0142f}*((paper+.144f*fibre)*(1.f-.53f*band));
            wave=.055f-.029f*band;rough=.355f-.25f*band;gloss=.158f+.584f*band;
        }
    }
    if(mesa30::exists(model)){
        stock=mesa30::stock(model);
        const V uv=p+stock;
        grain=grainField(uv);
        const float nap=noise(.134f*uv.x,.146f*uv.y);
        const float fibre=noise(1.34f*uv.x,1.52f*uv.y);
        const float pulp=1.f+.121f*grain+.073f*nap+.067f*fibre;
        if(material==M::Frame){
            base=V{.217f,.187f,.146f}*pulp;
            rough=.296f;gloss=.41f;metal=.47f;wave=.026f;
        }else if(material==M::Felt){
            const float dx=std::abs(std::remainder(atan2f(p.x,p.y)-tau/8,tau/4))*r;
            const float seam=.21f+.79f*ramp(.19f,.56f,dx);
            base=V{.044f,.041f,.039f}*(seam*(pulp+.29f*grain+.28f*fibre));
            rough=.44f;wave=.136f;gloss=.139f*seam;
        }else if(material==M::Paper||material==M::Surround){
            const float seal=ramp(116.8f,121.23f,r+.34f*fibre+.43f*nap);
            const float fold=ramp(120.f,124.f,r+.11f*grain);
            const float tooth=sinf(uv.x*4.22f+.24f*nap)*sinf(uv.y*4.15f+.22f*grain);
            base=mix(V{.035f,.0327f,.0308f},V{.0102f,.0095f,.0093f},seal)*(pulp+.059f*tooth);
            // Pressing brings the fibres on each convex rib to the surface.
            if(material==M::Paper && r>66.f && r<116.f)
                base=base*(1+.29f*(p.z-mesa30::cone(r)));
            wave=.038f+.019f*fold;rough=.49f-.344f*seal+.021f*nap;
            gloss=.085f+.379f*seal+.267f*fold;
        }else if(material==M::DustCap){
            const float glue=ramp(28.84f,29.52f,r+.16f*grain+.24f*nap);
            const float weave=sinf(uv.x*5.21f+.3f*nap)*sinf(uv.y*5.39f+.17f*grain);
            base=V{.0147f,.0133f,.0131f}*((pulp+.19f*weave)*(1-.59f*glue));
            wave=.049f-.027f*glue;rough=.309f-.186f*glue;gloss=.228f+.579f*glue;
        }else if(material==M::Bakelite){
            base=V{.0042f,.0038f,.0039f}*pulp;
            wave=.026f;rough=.164f;gloss=.537f;
        }
    }
    if(model==Model::Vintage30) {
        const float scuff=noise(.093f*p.x,.102f*p.y);
        const float grainScale=1+.193f*grain+.089f*scuff;
        if(material==M::Felt) {
            base=V{.047f,.045f,.041f}*grainScale;
            wave=.072f; rough=.418f; gloss=.14f;
        }
        if(material==M::Paper) {
            // Short black adhesive trails protect the lead-outs near the cap.
            const float t=atan2f(p.y,p.x);
            const float wire=ramp(1.33f,.57f,r*std::min(std::abs(t-.916f),std::abs(t+.61f))+.33f*scuff)
                *ramp(43.86f,40.5f,r)*ramp(27.f,30.f,r);
            base=V{.038f,.035f,.032f}*(grainScale*(1-.80f*wire));
            rough=.445f-.264f*wire;wave=.054f;gloss=.127f+wire*.24f;
        } else if(material==M::Surround) {
            base=V{.0118f,.0112f,.0111f}*grainScale;
            wave=.072f; rough=.169f;gloss=.59f;
        } else if(material==M::DustCap) {
            const float glue=ramp(27.29f,28.31f,r+.21f*grain);
            base=V{.0173f,.0166f,.0169f}*(grainScale*(1-.48f*glue));
            wave=.041f+.014f*glue; rough=.308f-.216f*glue; gloss=.146f+.678f*glue;
        }
    }
    if(model==Model::Shadow12) {
        const float scuff=noise(p.x*.054f,p.y*.073f);
        const float tooth=sinf(1.94f*p.x+.13f*scuff)*sinf(p.y*1.94f);
        if(material==M::Felt) {
            base=V{.038f,.037f,.034f}*(1+.25f*grain+.084f*scuff);
            wave=.072f; rough=.369f; gloss=.176f;
        } else if(material==M::Surround){
            base=V{.019f,.019f,.0176f}*(1+.41f*grain+.18f*scuff+.096f*tooth);
            wave=.051f; rough=.196f; gloss=.435f;
        } else if(material==M::Paper){
            base=V{.042f,.041f,.043f}*(1+.21f*grain+.118f*tooth+.08f*scuff);
            rough=.42f; wave=.037f; gloss=.106f;
        } else if(material==M::DustCap){
            float glue=ramp(45.f,45.68f,sqrtf(p.x*p.x+p.y*p.y)+grain*.36f);
            base=V{.033f,.031f,.031f}*(1+.23f*grain+.078f*scuff+.062f*tooth-.68f*glue);
            wave=.038f+glue*.023f; rough=.336f-.217f*glue; gloss=.195f+.55f*glue;
        }
    }
    // Print is an independent pass. Removing it reveals the *uncut* original
    // surface under the index, including its original roughness and anisotropy.
    if(model>=Model::Crown && model<Model::Lever) {
        inset=-100.f;
        auto stripe=[&](float lo,float hi,float halfWidth){
            return std::min({v-lo,hi-v,halfWidth-u});
        };
        switch(model) {
            case Model::Crown: {
                s.anodised=true;
                if(material==M::Copper) {
                    const float cut=ramp(142.95f,143.10f,p.z);
                    inset=stripe(17.6f,65.4f,4.18f);
                    blackInk=true;
                    base=V{.049f,.024f,.0053f};
                    tint={1.18f,.638f,.186f};
                    gloss=1.09f;
                    groove=.984f*cut;
                    rough=.078f+.03f*cut; wave=.0024f;
                } else {
                    base={.0097f,.0078f,.0071f};
                    s.grip=.89f; rough=.127f; gloss=.675f;
                }
                break;
            }
            case Model::Bar: {
                s.bar=true;
                const bool flat=material==M::Wing;
                const float face=ramp(114,131,p.z);
                const float sheen=flat?.17f+.83f*(1.f-face):1.f;
                base=mix(V{.0117f,.0118f,.0131f},V{.00395f,.00385f,.00418f},sheen);
                rough=mix(.212f,.051f,sheen); wave=mix(.022f,.0057f,sheen);
                gloss=.57f+.65f*sheen; s.grip=.31f;
                s.slope=flat?.23f:.08f;
                if(flat&&p.z>=27)inset=std::min(v-7.5f,6.57f-u);
                break;
            }
            case Model::Rail: {
                s.pointer=true;
                base=V{.00383f,.00375f,.0039f};
                wave=.0067f;
                gloss=1.157f;
                rough=.047f;
                if(v>27.f && p.z>7.5f) inset=std::min(pv::trench(u,v)-1.05f,118.6f-v);
                break;
            }
            case Model::Spear:
                if(material==M::Wing)inset=stripe(32,101,6.3f-4.1f*ramp(64,100,v));
                break;
            case Model::PowerSpear: {
                s.powerSpear=true;
                const bool wing=material==M::Enamel;
                base=V{.00415f,.00405f,.00446f};
                gloss=wing?1.03f:.91f;
                rough=wing?.057f:.064f;
                wave=wing?.0051f:.0063f;
                s.grip=.29f; s.slope=.24f;
                if(wing) {
                    // Short tapered enamel patch on the sloping point.
                    // Keep a narrow black border on all four sides.
                    const float cut=std::max({0.f,130.f-v,v-147.f});
                    const float width=9.f-.25f*(v-128.f);
                    inset=std::min(width-u,2.f-sqrtf(sq(std::max(0.f,u-width+2.f))+sq(cut)));
                    const float screw=ramp(-138.5f,-140.f,v)*ramp(20.3f,18.55f,std::hypot(u,p.z-51.f));
                    base=base*(1-.89f*screw);
                    gloss*=1-.96f*screw;
                }
                break;
            }
            case Model::Paddle:
                s.pointer=true;
                base=V{.0049f,.00455f,.0047f};
                wave=.0078f;
                gloss=1.13f;
                rough=.055f;
                if(material==M::Enamel){
                    // The ivory line stops just short of the rolled nose.
                    inset=stripe(8.7f,101.2f,3.98f-.54f*ramp(64,101,v));
                    rough=.071f; gloss=.96f;
                }
                break;
            case Model::Jazz: inset=stripe(8,59,5.9f);blackInk=true;break;
            case Model::JcDial: {
                s.jcDial=true;
                blackInk=true;
                if(material==M::Silver) {
                    tint=V{.959f,.976f,1.016f};
                    groove=1; rough=.127f; wave=.002f;
                } else {
                    const bool skirt=material==M::Mould;
                    base=skirt?V{.0088f,.0086f,.0104f}:V{.0043f,.0042f,.0051f};
                    gloss=skirt?.69f:.91f; rough=skirt?.132f:.073f;
                    wave=skirt?.0067f:.0061f;
                    s.slope=.29f; s.grip=.25f;
                }
                // Continue into the narrow seat visible at grazing angles.
                if(p.z>=118.3f){
                    const float cut=std::max({0.f,19.7f-v,v-55.4f});
                    inset=3.84f-std::hypot(u,cut);
                }else if(material==M::Mould){
                    // The second index is let into the sloping black
                    // flange. Both ends are below the elevated metal disc.
                    const float cut=std::max({0.f,74.9f-v,v-88.4f});
                    inset=1.55f-std::hypot(std::max(0.f,u-1.42f),cut);
                    blackInk=false;
                }
                break;
            }
            case Model::Hearth: inset=stripe(4,82,6.25f);break;
            case Model::Jet: {
                // Black moulded resin, polished sides and a softer crown.
                const bool skirt=material==M::Mould;
                const float crown=skirt?0.f:ramp(67.f,74.f,p.z);
                s.jet=true;
                base=mix(V{.007f,.00683f,.0071f},V{.0148f,.01465f,.01565f},crown);
                s.grip=.32f; s.slope=.45f;
                wave=.007f+.005f*crown;
                rough=skirt?.147f:.063f+.086f*crown;
                gloss=skirt?.31f:.86f-.32f*crown;
                if(skirt) {
                    // A second paint well at the outer edge is centred on
                    // the very same radial line as the pointer on the cap.
                    if(p.z>12.f)inset=3.97f-sqrtf(sq(u)+sq(v-85.2f));
                } else if(p.z>73.f) {
                    const float cut=std::max({0.f,6.21f-v,v-67.91f});
                    inset=std::min({4.75f-u,3.8f-cut,
                        1.7f-sqrtf(sq(std::max(0.f,u-3.05f))+sq(std::max(0.f,cut-2.1f)))});
                }
                break;
            }
            case Model::TsDrive: case Model::TsLevel: case Model::TsTone: {
                s.tsOffset=ts9::offset(model); s.tsLean=ts9::tilt(model);
                if(material==M::Silver) {
                    const float units=ts9::scale(model);
                    float width=units*(model==Model::TsTone?.546f:.584f);
                    float end=units*(model==Model::TsTone?2.08f:2.41f);
                    inset=width-std::hypot(u,std::max(0.f,end-v));
                    blackInk=true;
                    rough=.111f; wave=.0019f; groove=.970f;
                    tint={.993f,.965f,.938f};
                } else {
                    const bool grip=material==M::Fluted;
                    base=grip?V{.0073f,.0074f,.0084f}:V{.0049f,.0048f,.0057f};
                    rough=grip?.136f:.081f; gloss=grip?.61f:.87f;
                    wave=grip?.013f:.0054f;
                }
                break;
            }
            case Model::CaliforniaKnob: {
                s.california=true;
                const bool lever=material==M::Wing;
                const float skirt=ramp(5.f,34.f,p.z);
                base=mix(V{.567f,.403f,.206f},V{.873f,.685f,.391f},skirt);
                base=base*(1+.013f*grain+.004f*noise(p.x*.62f,p.z));
                gloss=lever?.97f:.86f;
                rough=lever?.053f:.072f;
                wave=lever?.0046f:.0061f;
                s.slope=.14f;
                if(lever && p.z>82.f) {
                    const float cut=std::max({0.f,3.8f-v,v-107.7f});
                    inset=3.32f-std::hypot(u,cut);
                    blackInk=true;
                }
                break;
            }
            case Model::TcKnob: {
                s.tcKnob=true;
                const float face=ramp(141.12f,144.4f,p.z);
                const float stipple=1-ramp(14.5f,18.5f,p.z);
                base=mix(V{.0043f,.00405f,.00451f},V{.0123f,.01166f,.0128f},face);
                wave=.0041f+.0096f*stipple;
                gloss=1.097f-.42f*face-.39f*stipple;
                rough=.044f+.091f*face+.064f*stipple;
                s.grip=.225f; s.slope=.24f;
                // The ivory paint bridges the lip in one continuous channel.
                if (p.z>10 && material==M::Enamel && v>0) {
                    const float cut=std::max({0.f,7.24f-v,15.1f-p.z});
                    inset=std::min({5.24f-u,4.56f-cut,
                         2.44f-std::hypot(std::max(0.f,u-2.8f),std::max(0.f,cut-2.12f))});
                }
                break;
            }
            case Model::MarkVKnob: case Model::MarkVSelector: {
                s.markV=true;
                const bool fluted=material==M::Enamel;
                const bool selector=model==Model::MarkVSelector;
                const bool knurl=selector && p.z<129;
                base={.0043f,.00405f,.00466f};
                wave=knurl?.013f:.0031f;
                gloss=knurl?.53f:fluted?1.05f:.93f;
                rough=knurl?.16f:fluted?.051f:.066f;
                s.grip=.236f; s.slope=.24f;
                if(selector && p.z>139) {
                    inset=9.31f-std::hypot(u,v-60.56f);
                    s.witness=true;
                } else if(!selector && fluted && p.z>124) {
                    inset=5.75f-std::hypot(u,std::max({0.f,7.64f-v,v-64.6f}));
                } else if(!selector && !fluted && p.z>15) {
                    inset=5.84f-std::hypot(u,v-83.11f);
                }
                break;
            }
            case Model::VhDial: {
                s.vhDial=true;
                if(material==M::Nickel) {
                    const float cut=ramp(148.8f,145.7f,p.z);
                    const float chamfer=lobef((r-31.26f)/1.84f)+lobef((r-17.35f)/1.19f);
                    base=V{.021f,.0176f,.0161f}*(1-.79f*cut);
                    tint=V{.383f,.334f,.301f}*((1+.21f*grain+.51f*chamfer)*(1-.43f*cut));
                    rough=.155f-.061f*chamfer;
                    gloss=.68f*(1-.89f*ramp(139,130,p.z)); wave=.023f; groove=.12f;
                } else {
                    const bool grip=material==M::Enamel;
                    base=V{.0044f,.0041f,.0046f};
                    gloss=grip?1.f:.89f;
                    wave=grip?.0037f:.0033f;
                    rough=grip?.052f:.079f;
                    s.slope=.24f; s.grip=.26f;
                    if(grip && v>50.f) {
                        // One continuous run of enamel along the narrow
                        // end, over the radius and onto the cap.
                        const float end=std::max({0.f,62.3f-v,46.f-p.z});
                        inset=5.96f-std::hypot(u,end);
                    }
                }
                break;
            }
            case Model::Dielectric: inset=stripe(33,85,6.45f);break;
            case Model::Ribbed: inset=stripe(9,84,6.09f);break;
            case Model::Speed: inset=stripe(36,91,5.66f);break;
            case Model::Ocean: inset=stripe(6,87.6f,5.35f);break;
            case Model::ShimmerKnob: {
                s.shimmer=true;
                const float face=ramp(102.f,113.f,p.z);
                const float line=lobef((r-78.25f)/1.07f)*ramp(106,110,p.z);
                const float mould=noise(p.x*.62f,p.y*.62f);
                base=V{.0191f,.0189f,.0196f}*((.63f+.37f*face)*(1-.55f*line)*(1+.23f*mould));
                rough=.198f; wave=.031f; gloss=(.453f+.237f*face)*(1-.55f*line);
                s.slope=.24f;
                s.grip=.55f;
                if(p.z>112.f)inset=stripe(47.f,72.f,3.19f);
                break;
            }
            case Model::OctaveBar: {
                s.octave=true;
                const bool handle=material==M::Wing;
                // Warm opaque ivory, gently diffused across the lower skirt.
                base=handle?V{.836f,.785f,.632f}:V{.75f,.687f,.552f};
                rough=handle?.107f:.144f; wave=handle?.0056f:.008f;
                gloss=handle?.91f:.79f; s.slope=.15f;
                // Slight radius on the low end of the ink channel and a
                // clean termination before the rolled nose turns downward.
                if(handle && p.z>97) {
                    const float cut=std::max(0.f,20.f-v);
                    inset=std::min(86.7f-v,3.14f-sqrtf(u*u+cut*cut));
                    blackInk=true;
                }
                break;
            }
            case Model::DriverCap: {
                s.driver=true;
                if(material==M::Amber) {
                    base={.952f,.643f,.0062f};
                    rough=.115f; wave=.0041f; gloss=.83f;
                    s.slope=.243f;
                    inset=stripe(2.5f,57.4f,2.77f);
                    blackInk=true;
                } else {
                    const bool skirt=material==M::Bakelite;
                    base=skirt?V{.005f,.0047f,.0046f}:V{.0088f,.0086f,.00859f};
                    rough=skirt?.079f:.115f; gloss=skirt?.85f:.67f;
                    wave=skirt?.007f:.0102f;
                    s.grip=.89f;
                }
                break;
            }
            case Model::CompactGrip: case Model::CompactOD: case Model::CompactLevel: {
                s.compact=true;
                s.ochre=model==Model::CompactOD;
                const bool level=model==Model::CompactLevel;
                if(material==M::Silver) {
                    tint=s.ochre ? V{1.007f,1.002f,.981f} : V{1.005f,1.005f,1.025f};
                    rough=.117f;
                } else {
                    if(material==M::Fluted||!level)
                        inset=stripe(level?69.6f:49.1f,97.f,level?6.65f:s.ochre?4.1f:5.25f);
                    base=V{.0093f,.0095f,.0112f}*(.73f+.27f*ramp(18,122,p.z));
                    rough=material==M::Fluted?(s.ochre?.053f:.061f):.044f;
                    gloss=.885f;
                    wave=.0081f;
                }
                break;
            }
            case Model::Radio: {
                const float wall=ramp(81.f,92.f,r);
                const float halo=ramp(109.24f,102.f,p.z);
                const float warm=noise(.059f*p.x,.062f*p.y);
                base=V{.836f,.754f,.557f}*((1-.168f*halo-.094f*wall)*(1+.018f*warm+.024f*grain));
                s.normal+=V{.004f*sinf(.079f*p.x),.003f*sinf(.073f*p.y),0}*(1-wall);
                s.grip=halo*.64f;
                wave=.004f+.006f*wall;
                rough=.116f-.043f*wall;
                gloss=.43f+.178f*wall;
                s.slope=.16f;
                const float stripeWidth=3.35f+.47f*halo;
                inset=stripe(2.2f,98.f,stripeWidth);
                if(v<2.2f)inset=stripeWidth-std::hypot(u,2.2f-v);
                blackInk=true;
                break;
            }
            case Model::Skirted: {
                // Silk-screened numbers need a low-gloss skirt. Only the
                // raised flutes and the outer rolled edge are burnished.
                const bool cap=material==M::Enamel;
                const bool skirt=!cap && p.z<20.1f && r>52.f;
                const float rolledEdge=skirt ? ramp(87.8f,92.f,r) : 0.f;
                rough=cap ? .143f : (skirt ? .145f-.082f*rolledEdge : .071f);
                gloss=cap ? .947f : (skirt ? .67f+.21f*rolledEdge : .83f);
                base=cap ? V{.011f,.0107f,.0116f} : skirt ? V{.0102f,.0095f,.0083f} : V{.0095f,.0093f,.0091f};
                wave=cap?.0058f:skirt?.015f:.011f;
                if (!skirt && !cap) {
                    const float land=ramp(45.f,50.f,r);
                    base=base*(.76f+1.17f*land);
                    s.grip=ramp(19.2f,26.f,p.z)*ramp(41.f,46.f,r);
                }
                base=base*(1+grain*(cap?.077f:.058f));
                if(cap) {
                    // Restrained mould draft. A stationary reflection moves
                    // across this slight imperfection while the die turns.
                    s.silk=1;
                    const float cut=ramp(39.f,28.f,r);
                    s.normal+=V{.013f+.006f*sinf(.113f*p.x),-.008f+.007f*sinf(.093f*p.y),0}*cut;
                }
                break;
            }
            case Model::Cream:
                if(material==M::Ivory){base={.797f,.674f,.465f};wave=.014f;rough=.114f;}
                inset=stripe(2,76.8f,6.52f);blackInk=true;break;
            case Model::CompactMT: case Model::CompactDist: case Model::Inner: case Model::Band: {
                s.graphite=true;
                s.dist=model==Model::CompactDist;
                const bool low=model==Model::Band;
                s.eqRing=low;
                const bool upper=model==Model::Inner;
                const float h=low?76.1f:upper?115.f:160.f;
                const float face=ramp(h-6.1f,h-3.38f,p.z);
                // The original has a short, round-ended pad print on the
                // cap only. Nothing wraps down the front of the ribs.
                const float head=low?80.92f:upper?67.f:68.9f;
                const float tail=low?74.88f:upper?39.5f:53.4f;
                const float width=low?5.83f:upper?10.32f:7.24f;
                if(p.z>h-4.8f)inset=width-std::hypot(u,std::max({tail-v,v-head,0.f}));
                const float hole=low?ramp(68,59,r):0;
                base=V{.0077f,.0084f,.0095f}*((1.f+.33f*face)*(1-.64f*hole));
                rough=.069f+face*.093f;
                gloss=(.94f-.24f*face)*(1-.84f*hole);
                wave=.0067f;
                s.grip=.53f;
                break;
            }
            default: break;
        }
        if (p.z<6.f) inset=-100.f;
    }
    // The lip blocks the soft box progressively as the key travels
    // into the aperture. Keep this term out of the silk screen.
    if(model==Model::JvmPower) {
        s.jvmPower=true;
        const float edge=1.f-.4f*ramp(64.f,86.f,u);
        const float seam=lobef((std::abs(v)-95.f)/2.64f);
        base=V{.367f,.0027f,.0037f}*((.86f+.092f*noise(p.x*.067f,.41f*p.z)-.23f*seam)*edge);
        base+=V{.046f,.001f,.0006f}*lobef((v+13.f)/51.f);
        base=base*(1.f-.34f*ramp(.69f,.92f,std::abs(v)/119.f));
        rough=.038f; gloss=.824f; wave=.0021f;
        tint={1.f,.9f,.886f};
    }
    if(model==Model::PowerAmber) {
        s.powerAmber=true;
        base=powerball::resin(p,s.normal,stock.z);
        grain*=.28f;
        rough=.042f; gloss=.9f; wave=.0021f;
        tint={1.f,.896f,.759f};
    }
    if(model==Model::V3Slide) {
        const float side=ramp(48,66,p.z);
        s.v3Slide=true;
        base=V{.00995f,.01026f,.01142f}*(.76f+.24f*side);
        gloss=.337f+side*.678f;rough=.113f;wave=.011f;
    }
    if(model==Model::PvPower||model==Model::V3Power) {
        s.pvPower=true;
        const float dust=noise(.5f*p.x,.5f*v);
        const float edge=lobef((std::abs(v)-95.5f)/1.34f);
        base=V{.0093f,.0095f,.0109f}*(.97f+.11f*dust-.27f*edge);
        gloss=.827f; rough=.109f; wave=.013f;
    }
    if(model>=Model::KeyMetal) {
        const float access=ramp(7.f,52.f,p.z);
        s.channelKey=model==Model::KeyMode;
        const float radial=s.channelKey?std::abs(v)/55.5f:r/107.f;
        const float wall=1.f-(1-access)*(.19f+.27f*ramp(.36f,.98f,radial));
        base=base*(wall*(.46f+.54f*access));
        gloss*=wall*(.27f+.73f*access);
        if(model==Model::PvKey) {
            const float light=ramp(13.f,103.f,p.z);
            const float clearance=ramp(.21f,.89f,access);
            const float lip=ramp(67,107,std::max(u,std::abs(v)));
            base=V{.863f,.81f,.654f}*((1-.39f*lip*(1-clearance))*(.294f+.69f*light));
            base+=V{.028f,.018f,.006f}*(1-light);
            gloss=.34f+.46f*light;
            rough=.096f; wave=.0067f;
        }
        if(model==Model::PowerKey) {
            s.powerKey=true;
            s.slope=.075f;
            base=powerball::plastic(p,s.normal);
            gloss=.36f+.49f*access;
            rough=.096f; wave=.004f; grain*=.28f;
        }
        if(model==Model::KeyMetal) {
            tint=tint*V{.94f,.875f,.80f};
            rough=.109f+(1-access)*.04f;
        }
    }
    if(octavePlunger(model) || shimmerPlunger(model) || model==Model::OctaveVoice) {
        const bool stem=material==M::Polished || material==M::Chrome;
        const bool disk=material==M::Steel && p.z>(shimmerPlunger(model)?62:70);
        const bool flat=material==M::Nickel;
        s.actuator=true;
        s.blackPanel=true;
        if(metal>.1f) {
            rough=stem?.057f:(disk?.122f:.109f);
            wave=stem?.0086f:(disk?.0102f:.015f);
            gloss=stem?1.19f:(disk?1.f:1.28f);
            const bool right=model==Model::OctaveUp || model==Model::ShimmerBypass;
            const float offset=right?11.79f:0.f;
            const float scuff=noise(.074f*p.x+offset,.15f*p.z+.093f*p.y);
            tint=(flat?V{1.f,.893f,.737f}:V{1.f,.94f,.867f})*(1.f+.081f*grain+.077f*scuff);
            base=V{.035f,.031f,.029f}*(1.f+.097f*scuff);
            if(flat)s.slope=.23f;
            if(shimmerPlunger(model)){
                gloss*=disk?.902f:(flat?.724f:.9f);
                tint=tint*V{1.f,.974f,.913f};
                wave*=.74f;
                s.shimmer=true;
            }
            if(disk && (octavePlunger(model)||shimmerPlunger(model))) {
                groove=.73f;
                tint=tint*V{.923f,.932f,.96f};
                s.travel=shimmerPlunger(model)?ramp(57,127,p.z):ramp(64.f,146.f,p.z);
                s.rightOctave=right;
            }
        }
    }
    if(model==Model::DriverFoot) {
        s.actuator=true;
        if(material==M::Ring) {
            rough=.143f; gloss=.83f;
            tint=tint*V{1.06f,.961f,.892f};
        }
    }
    V n=s.normal;
    if(inset>-.87f) {
        s.inlay=true;
        float wall=lobef((inset+.37f)/.32f);
        V ink=blackInk?V{.004f,.00355f,.0033f}:V{.901f,.864f,.774f};
        if(model==Model::Ocean)ink={.683f,.956f,.961f};
        if(s.graphite)ink={.912f,.925f,.952f};
        if(s.bar)ink=V{.929f,.921f,.887f}*(.773f+.227f*ramp(64,127,p.z));
        if(s.pointer)ink=V{.853f,.848f,.789f}*(.918f+.074f*ramp(64,114,p.z));
        if(s.ochre)ink={.86f,.793f,.603f};
        if(s.jet)ink=V{.889f,.874f,.817f}*(.897f+.103f*ramp(69.f,85.f,p.z));
        if(s.powerSpear)ink={.93f,.923f,.89f};
        if(s.tcKnob)ink=V{.947f,.933f,.893f}*(.566f+.421f*ramp(86.f,145.f,p.z));
        if(s.markV)ink=s.witness?V{.99f,.837f,.494f}:V{.984f,.927f,.784f};
        if(s.vhDial)ink={.986f,.979f,.948f};
        if(s.jcDial&&!blackInk)ink={.684f,.691f,.699f};
        s.ink=mix(V{.002f,.002f,.002f},ink,ramp(-.17f,.78f,inset))*
              ((1+grain*.051f)*(1-.68f*wall));
    }
    V radial=V{p.x,p.y,0}/std::max(.05f,r);
    if(groove>0){
        float cut=.55f*sinf(r*5.45f)+.55f*sinf(r*3.22f)+.53f*noise(r*3,7.23f);
        if(s.jcDial)cut*=.55f;
        if(s.tsLean)cut*=.813f;
        if(s.rightOctave)cut=.55f*sinf(r*4.29f)+.52f*sinf(r*3.93f)+.47f*noise(r*3.2f,19.86f);
        n+=radial*(groove*cut*.022f);
        s.lathe=groove*ramp(.95f,.999f,s.normal.z);
        tint=tint*(1.f+.096f*grain+.185f*cut*groove);
    }
    const V tex=p+stock;
    float warp=noise(tex.x*.119f,tex.y*.119f);
    float fine=noise(tex.x*2.f,tex.y*2.f);
    if(model>=Model::Lever && metal>.1f){
        float hair=lobef((noise(p.x*.027f,p.y*.063f)-.13f)*78.f)*ramp(-.25f,.76f,warp);
        float wire=noise(r*3.48f,1.23f);
        float burr=.57f*hair+.21f*wire+.074f*noise(p.x*1.52f,p.y*1.49f);
        n+=V{burr,-.53f*burr,.65f*burr}*.074f;
        tint=tint*(1+.099f*grain+.055f*warp+.204f*burr);
        if(material==M::Nickel && p.z>48) {
            n+=V{.025f,.012f,0}*noise(p.x*.245f,p.y*.154f);
        }
    }
    if(model==Model::MarkFader && material==M::Mould) {
        const float grip=ramp(77.f,83.f,p.z)*ramp(6.6f,2.1f,v<0?-v:v);
        base=mix(V{.0125f,.0118f,.011f},V{.131f,.118f,.1f},grip);
        base=base*(1+.143f*grain+.08f*warp);
        rough=.143f-.057f*grip;
        wave=.012f;
        s.slope=.325f;
        gloss=.81f;
    }
    if((markLever(model)||model==Model::V3Toggle) && metal>.1f) {
        const bool stem=material==M::Polished||material==M::Chrome;
        const bool nut=material==M::Nickel;
        const bool thread=material==M::Ring;
        const float scuff=noise(.056f*p.x,.14f*p.z+.075f*p.y);
        if(stem||nut||thread) {
            rough=stem?.057f:(nut?.109f:.084f);
            wave=stem?.0084f:(nut?.021f:.009f);
            tint=(stem?V{.98f,.919f,.82f}:V{.946f,.839f,.66f})*(1+(stem?.044f:.115f)*grain+.092f*scuff);
            base=(stem?V{.035f,.028f,.021f}:V{.073f,.059f,.037f})*(1+.093f*grain+.178f*scuff);
            if(nut) {gloss=1.36f; s.slope=.29f;}
            if(stem) gloss=1.15f;
            if(model==Model::V3Toggle){
                tint=tint*V{.989f,1.036f,1.139f};
                s.v3Stem=stem;
                if(stem)s.travel=ramp(199.f,212.f,(p-V{0,0,34.f}).length());
                gloss*=thread?.909f:.934f;
                rough+=stem?.014f:.004f;
            }
            if(model==Model::MarkPower || model==Model::TcPower) {
                gloss*=nut?.95f:.91f;
                tint=tint*V{1.f,.962f,.9f};
                rough+=stem?.014f:.006f;
            }
        }
    }
    if(hiLever(model) && metal>.1f) {
        const bool stem=material==M::Chrome;
        const bool cup=material==M::Nickel;
        const bool input=model==Model::HiInput||model==Model::JetInput;
        s.hiBat=stem||material==M::Polished;
        s.travel=stem?ramp(154.f,180.f,(p-V{0,0,26.f}).length()):1.f;
        const float cut=cup?ramp(85.f,93.f,r)*ramp(18.f,14.f,p.z):0.f;
        const float latheCut=noise(r*1.65f,3.8f)+.53f*sinf(r*6.28f);
        const float turning=cup?ramp(68.f,79.f,r)*ramp(104.f,97.f,r):0.f;
        n+=radial*(turning*.011f*latheCut);
        rough=stem?.058f:(cup?.097f+.068f*cut:.064f);
        wave=stem?.0041f:(cup?.009f:.006f);
        const float speck=input?noise(p.x*.968f+27.f,p.y*1.711f):grain;
        base=(stem?V{.039f,.031f,.024f}:V{.061f,.048f,.031f})*(1+.085f*speck+.091f*warp);
        tint=(stem?V{1.f,.89f,.74f}:V{.993f,.839f,.66f})*
            (1+(stem?.037f:.093f)*speck+.044f*turning*latheCut+.052f*warp);
        gloss=stem?1.12f:(cup?1.04f:1.09f);
        if(input)tint=tint*V{1.018f,.99f,.984f};
        if(jetLever(model)) {
            // Cool nickel on the Jet City panel. The taper sees a darker
            // faceplate near the swivel; keep the two tip softboxes bright.
            const float distance=(p-V{0,0,26.f}).length();
            if(stem)s.travel=ramp(198.f,219.f,distance);
            const float neck=stem?ramp(117.f,33.f,distance):0.f;
            const float shade=1.f-.36f*neck-.095f*ramp(-.18f,-.89f,n.y);
            base=base*V{.844f,.928f,1.083f}*shade;
            tint=tint*V{.939f,1.008f,1.185f}*shade;
            rough+=stem?.0062f:.003f;
        }
    }
    if(model==Model::V3Socket && material==M::Gasket) {
        const float collar=.54f+.46f*ramp(99,110,r);
        base=V{.021f,.0205f,.0208f}*(1.f+.14f*grain);
        gloss=.79f*collar; rough=.176f-.093f*collar;wave=.011f;
    }
    if(model==Model::V3Socket && material==M::Nickel) {
        tint=tint*V{1.137f,1.182f,1.255f};
        gloss*=1.22f;
    }
    if(model==Model::PvScrew) {
        const float cavity=ramp(5.f,20.f,54.1f-16.7f*sq(r/80.f)-p.z)*ramp(66,53,r);
        const float crown=material==M::Nickel?1.f:0.f;
        metal=0;
        base=V{.00495f,.0047f,.00463f}*(.73f+.27f*crown-.54f*cavity);
        tint=V{.989f,.985f,.972f}*(.79f+.21f*crown-.611f*cavity);
        wave=.011f;
        groove=0.f;
        s.lathe=0.f;
        gloss=.39f+.573f*crown-.44f*cavity;
        rough=.143f-.09f*crown+.105f*cavity;
    }
    if(model==Model::Phillips && material==M::Nickel) {
        // Light grazing a burnished rim stays sharp. Inside the punched
        // recess the reflection sees oxidised metal instead of the softbox.
        const float cavity=ramp(5.f,20.f,54.1f-16.7f*sq(r/80.f)-p.z)*ramp(66,53,r);
        base=base*(1-.76f*cavity);
        tint=tint*(1-.895f*cavity);
        rough+=.19f*cavity;
        gloss*=1-.56f*cavity;
    }
    n+=(V{grain+.46f*warp, fine+.5f*noise(tex.x*.153f+7,tex.y*.195f),0})*wave;
    if(material==M::Bakelite||material==M::Wing||material==M::Sleeve) {
        float scar=lobef((noise(p.x*.089f,p.y*.19f)-.15f)*31.f)*ramp(.21f,.79f,warp);
        float fleck=ramp(.9f,1.4f,grain);
        n+=V{.04f,-.013f,0}*scar+V{.035f,.043f,0}*fleck;
        base+=white*(scar*.011f+.017f*fleck);
        polish=material==M::Sleeve && model==Model::Mini?.015f:.006f;
    }
    if(material==M::Fluted||material==M::Rubber||material==M::Carbon) s.slope=.113f;
    s.normal=n.normalized();
    s.rough=rough*(1+grain*.071f+warp*.028f);
    s.pigment=base*(1+grain*(model==Model::Radio?.022f:(s.octave?.032f:.138f))+warp*.031f);
    s.spec=tint*(1+grain*.081f);
    s.variance=grain;
    s.metal=metal;
    s.polish=polish;
    s.gloss=gloss;
}
inline void bake(Surface& s,const Scene& scene,const Hit& hit,Model model,V p,V camera,int samples,uint32_t seed,V stock) {
    s.position=p;
    s.normal=hit.normal();
    if(s.normal.dot(camera)<0)s.normal=-s.normal;
    paint(s,model,hit.tri->material,stock);
    // The white line wraps down the large grip and along its skirt.
    // Looking past the far ridge, only the upper run remains legible.
    // Fade the return in object space so a glancing view cannot read
    // as a second isolated indicator. A front-facing leg stays whole.
    if(model==Model::CompactOD && s.inlay) {
        // The vintage line is narrower. At grazing angles its projected
        // width on the vertical wall falls below one display pixel. Taper
        // the paint down the wall before its return along the lower rim.
        const float side=ramp(.048f,.114f,camera.y);
        const float wall=ramp(.002f,.074f,camera.y);
        const float visible=mix(side,wall,ramp(32.f,91.f,p.z));
        s.inkVisibility=mix(visible,1.f,ramp(107.f,118.5f,p.z));
    }
    if(model==Model::CompactGrip && s.inlay && p.z<36.f) {
        // At exactly 3 or 9 o'clock the vertical connecting line has
        // zero projected width. Include the skirt only as it comes into view.
        const float side=ramp(.002f,.044f,camera.y);
        s.inkVisibility=mix(side,1.f,ramp(31.5f,36.f,p.z));
    }
    // A grazing projection of the tall ribbed cap can sample the paint
    // on the hidden vertical wall through tiny gaps in the silhouette.
    // End the readable line on the rolled shoulder in that orientation.
    if(model==Model::CompactLevel && s.inlay && p.z<153.7f) {
        const float side=ramp(.002f,.044f,camera.y);
        s.inkVisibility=mix(side,1.f,ramp(148.8f,153.7f,p.z));
    }
    V n=s.normal;
    s.direction=reflect(camera,n);
    V origin=p+n*.025f;
    Hit bounce=scene.shoot({origin,s.direction});
    if(bounce.tri) {
        s.occluded=(s.v3Stem&&bounce.tri->material!=M::Polished)?.637f:.97f;
        if(s.hiBat)s.occluded=.575f;
        V normal=bounce.normal();
        if(normal.dot(s.direction)>0)normal=-normal;
        s.direction=reflect(-s.direction,normal);
        s.rough+=.09f;
    }
    V u=(std::abs(n.z)>.94f?V{0,1,0}:up).cross(n).normalized();
    V v=n.cross(u);
    float obscured=0.f;
    V covered{};
    float start=random(seed)*tau;
    for(int j=0;j<samples;j++) {
        float phi=start+j*2.39996323f;
        float a=(j+.5f)/samples;
        V dir=(u*cosf(phi)+v*sinf(phi))*sqrtf(a)+n*sqrtf(1-a);
        if(dir.z<0) obscured+=.44f;
        else if(scene.blocked(origin,dir,145)){
            obscured+=1.f;
            covered+=dir;
        }
    }
    s.ao=std::max(.07f,1-obscured/samples);
    s.covered=covered/float(samples);
    if(model>=Model::Lever && p.z<55 && n.z>.2f){
        const int count=std::max(8,samples/2);
        float access=0;
        for(int i=0;i<count;i++){
            float theta=start+i*2.39996323f;
            float r=sqrtf((i+.5f)/count);
            V ray=V{-.38f,.491f,1.f}+V{cosf(theta),sinf(theta),0}*(r*.323f);
            if(!scene.blocked(origin,ray))access+=1;
        }
        s.keyAccess=.52f+.48f*access/count;
    }
}
struct LightPasses { V body, highlight, index; };
inline LightPasses shade(const Surface& s,Orientation angle) {
    V n=angle(s.normal);
    V dir=angle(s.direction);
    float facing=saturate(s.ochre?.9645f*n.z-.2643f*n.y:(s.compact||s.graphite)?.977f*n.z-.214f*n.y:n.z);
    if(s.bar)facing=saturate(.9813f*n.z-.19234f*n.y);
    if(s.pointer||s.powerSpear)facing=saturate(.99742f*n.z-.07181f*n.y);
    if(s.tsLean)facing=saturate((n.z-s.tsLean*n.y-s.tsOffset*n.x)/sqrtf(1+sq(s.tsLean)+sq(s.tsOffset)));
    if(s.california)facing=saturate((n.z-california::tilt*n.y)/sqrtf(1+sq(california::tilt)));
    if(s.tcKnob)facing=saturate((n.z-tripleCrown::tilt*n.y)/sqrtf(1+sq(tripleCrown::tilt)));
    if(s.markV)facing=saturate((n.z-markFive::tilt*n.y)/sqrtf(1+sq(markFive::tilt)));
    if(s.vhDial)facing=saturate((n.z-vh4::tilt*n.y)/sqrtf(1+sq(vh4::tilt)));
    if(s.jcDial)facing=saturate((n.z-jc120::tilt*n.y)/sqrtf(1+sq(jc120::tilt)));
    float fresnel=.0405f+(s.pointer?.721f:.92f)*power5(1-facing);
    float ao=s.ao;
    float ground=.9f+.1f*ramp(0,20,s.position.z);
    V pos=angle(s.position);
    float shadowing=1-saturate(angle({s.covered.x,s.covered.y,0.f}).dot(key)*3.1f);
    float grad=(pos.y*.817f-pos.x*.579f)*(1.f/78);
    float diffuse=.185f+std::max(0.f,key.dot(n))*(1.12f*shadowing)+std::max(0.f,fill.dot(n))*.23f+
        std::max(0.f,rim.dot(n))*.135f;
    V lit=s.pigment*(diffuse*ao*ground*(1+grad*s.slope));
    if(s.grip>.01f) {
        // Weak bounce from the return on the lower side of the skirt.
        // The small flutes remain legible as the grip passes through shade.
        const float side=std::max(0.f,n.dot(V{.48f,-.771f,.39f}));
        lit+=s.pigment*(s.grip*(.09f+.29f*side)*ramp(-6.f,-39.f,pos.y)*(.24f+.76f*ao));
    }
    V skyPower=studioSky(dir,s.rough,s.metal);
    if(s.tsLean && s.metal<.5f) {
        const float side=ramp(.29f,-.59f,dir.z);
        const float card=lobef((dir.x+.536f)/.22f)+.36f*lobef((dir.x-.573f)/.165f);
        const float bounce=side*(.059f+.136f*ramp(-80.f,80.f,pos.x));
        skyPower=skyPower*.83f+V{.147f,.226f,.134f}*bounce+
            V{.174f,.168f,.161f}*(side*card*(.42f+.58f*ramp(-72.f,55.f,pos.y)));
    }
    if(s.tcKnob)skyPower=tripleCrown::reflection(skyPower,dir,pos);
    if(s.markV)skyPower=markFive::reflection(skyPower,dir,pos);
    if(s.vhDial && s.metal<.5f)skyPower=vh4::reflection(skyPower,dir,pos);
    if(s.jcDial && s.metal<.5f)skyPower=jc120::plastic(skyPower,dir,n,pos);
    if(s.powerSpear) {
        // The narrow edge sees the mirror plate, broken up by the dark
        // lower rail. The broad upper crest reflects an overhead diffuser.
        const float window=lobef((dir.x+.27f)/.304f)*lobef((dir.y-.37f+.16f*dir.x)/.184f);
        const float silk=lobef((dir.y-.235f-.28f*dir.x)/.068f)*lobef((dir.x-.21f)/.29f);
        const float strip=lobef((dir.y-.294f+.27f*dir.x)/.036f)*lobef((dir.x+.174f)/.223f);
        const float rail=lobef((dir.x-.143f-.14f*dir.y)/.047f)*lobef((dir.y-.08f)/.183f);
        const float lip=lobef((dir.y+.095f-.18f*dir.x)/.044f)*lobef((dir.x-.139f)/.153f);
        const float plate=lobef((dir.y-.16f-.14f*dir.x)/.112f);
        const float edge=lobef((dir.x+.184f)/.186f)*ramp(-.26f,.13f,dir.y);
        const float panel=ramp(.12f,-.79f,dir.z);
        skyPower=skyPower*(.76f-.62f*panel)
            +sky*((3.35f*window+1.56f*silk+3.46f*strip+.36f*rail+.23f*lip)*ramp(.3f,.78f,dir.z))
            +white*(panel*(.018f+.085f*plate+.147f*edge));
    }
    if(s.jet) {
        // The large upper silk reflects diffusely across the domed face.
        // Narrow edge strips sweep through the glossy finger recesses.
        const float side=ramp(-.08f,-.83f,dir.z);
        const float bounce=lobef((dir.x+.27f)/.224f)*lobef((dir.y-.374f+.155f*dir.x)/.237f);
        const float broad=lobef((dir.x-.043f)/.439f)*lobef((dir.y-.322f-.24f*dir.x)/.284f);
        const float returnLeft=lobef((dir.y-.128f)/.15f)*lobef((dir.x+.16f)/.18f);
        const float returnRight=lobef((dir.y-.133f)/.197f)*lobef((dir.x-.217f)/.146f);
        const float sheen=lobef((dir.y+.21f)/.076f)*lobef((dir.x+.036f)/.112f);
        skyPower=skyPower*.77f+sky*((2.23f*bounce+.46f*broad)*ramp(.68f,.95f,dir.z)
            +(.26f*returnLeft+.19f*returnRight+.068f*sheen)*side*ramp(16,54,pos.z));
    }
    if(s.pointer){
        // Black phenolic resin sees the satin panel behind the grip.
        // Match the horizontal grain and a softer reflection of the top lip.
        const float side=lobef((dir.x+.425f)/.217f)+.58f*lobef((dir.x-.517f)/.149f);
        const float stripe=lobef((dir.y-.37f+.16f*dir.x)/.107f);
        const float wall=ramp(.12f,-.5f,dir.z);
        const float window=lobef((dir.x+.32f)/.38f)*lobef((dir.y-.37f)/.21f);
        const float card=lobef((dir.x-.21f-.13f*dir.y)/.22f)*lobef((dir.y-.198f)/.053f);
        const float blue=lobef((dir.x-.61f)/.16f)*lobef((dir.y-.47f)/.34f);
        const float below=ramp(.47f,-.34f,dir.z);
        const float ledge=ramp(-.48f,-.92f,dir.z);
        const float across=ramp(-.35f,.48f,n.y);
        // The narrow upper edge of the housing masks the front edge of
        // the light. The highlight on the shoulder stops short of the panel.
        const float bevel=ramp(9,65,pos.z)*(1.f-.39f*ledge);
        const float halo=lobef((n.x+.34f)/.67f)*ramp(.21f,.814f,n.y);
        const float wallCard=lobef((dir.y-.512f-.178f*dir.x)/.172f)*lobef((dir.x+.27f)/.63f);
        const float lowerRim=lobef((dir.y+.539f)/.075f)*lobef((dir.x-.49f)/.31f);
        skyPower=skyPower*(1-.632f*below)+sky*((4.25f*window+2.49f*card+2.93f*blue)*ramp(.14f,.67f,dir.z));
        const float tilted=lobef((dir.y+.08f+.32f*dir.x)/.144f);
        skyPower=skyPower*.87f + sky*((.128f*across+1.31f*halo+2.63f*wallCard+.86f*lowerRim)*below*bevel)
            + V{.992f,.976f,.96f}*
            (wall*(.013f+.035f*side+.053f*stripe)+ramp(.18f,.89f,dir.z)*(.041f+.126f*tilted));
    }
    if(s.bar) {
        const float surface=ramp(119,132,pos.z);
        const float bounce=ramp(-.08f,-.79f,dir.z);
        const float flange=lobef((dir.x+.62f)/.22f)*lobef((dir.y-.58f)/.33f);
        const float window=lobef((dir.x+.209f)/.37f)*lobef((dir.y-.245f+.192f*dir.x)/.112f);
        const float strip=lobef((dir.x-.49f)/.169f)*lobef((dir.y-.219f)/.08f);
        const float band=lobef((dir.y+.21f-.118f*dir.x)/.19f);
        const float arch=lobef((dir.y+.042f+.308f*dir.x)/.240f);
        skyPower=skyPower*((1-.714f*bounce)*(.98f-.25f*surface))+
            sky*((surface*(.12f+.17f*arch)+4.67f*window+1.6f*strip+2.35f*flange)*ramp(.02f,.81f,dir.z)
                 +(.116f*band+.039f+.045f*lobef((dir.x+.27f)/.34f))*bounce);
    }
    if(s.hiBat) {
        // The narrow wall of the polished stem reflects the plated cup.
        // At the round end the two broad cards are seen above the desk.
        const float u=n.x-.14f*n.y;
        const float left=lobef((u+.497f)/.151f);
        const float right=lobef((u-.577f)/.193f);
        const float wall=.135f+.49f*ramp(.69f,-.21f,n.y);
        const float keyCard=lobef((dir.x+.475f-.132f*dir.y)/.235f)*lobef((dir.y-.37f)/.317f);
        const float fillCard=lobef((dir.x-.455f+.097f*dir.y)/.23f)*lobef((dir.y-.43f)/.294f);
        const float table=lobef((dir.y+.737f)/.194f)*ramp(-.89f,-.27f,dir.z);
        const float overhead=ramp(-.24f,.75f,dir.y)*ramp(-.45f,.69f,dir.z);
        V tip=skyPower*.363f+sky*((3.86f*keyCard+2.55f*fillCard)*ramp(-.18f,.61f,dir.z)+
            .419f*table+.267f*overhead+.069f*ramp(.2f,-.48f,dir.z));
        skyPower=mix(white*(wall+.945f*left+.611f*right)+skyPower*.115f,tip,s.travel);
    }
    if(s.v3Stem) {
        // At the polished tip the flags and table reflect around the
        // softbox. The shaft sees an aperture in the dark faceplate.
        const float window=lobef((dir.x+.379f)/.446f)*lobef((dir.y-.37f+.28f*dir.x)/.32f);
        const float table=lobef((dir.y+.737f)/.179f)*ramp(-.89f,-.27f,dir.z);
        const float card=lobef((dir.x+.619f+.06f*dir.y)/.171f)+.36f*lobef((dir.x-.67f)/.11f);
        const float bevel=ramp(-.23f,-.72f,dir.z);
        const float overhead=ramp(-.235f,.75f,dir.y)*ramp(-.45f,.69f,dir.z);
        skyPower=skyPower*.297f+sky*(.011f+1.86f*window+.271f*table+.277f*overhead)+
              tungsten*(.438f*card*(.38f+.62f*bevel)+bevel*.114f);
        const float side=n.x-.024f*n.z+.057f*n.y;
        const float left=lobef((side+.376f)/.183f);
        const float right=lobef((side-.578f)/.1f);
        const float wall=.042f+.158f*ramp(.68f,-.21f,n.y);
        const float bar=(.259f+.52f*left+.115f*right)*ramp(-.182f,.68f,n.y);
        skyPower=mix(V{1.f,.944f,.875f}*(wall+bar+.69f*left+.42f*right)+skyPower*.146f,
            skyPower,s.travel);
    }
    if(s.v3Slide) {
        const float stripe=lobef((dir.y-.32f)/.153f)*ramp(.44f,.939f,dir.z);
        skyPower+=sky*((.978f+2.92f*lobef((dir.x+.146f)/.37f))*stripe);
    }
    if(s.powerAmber)skyPower=powerball::reflection(skyPower,dir,n);
    if(s.powerKey)skyPower=powerball::bounce(skyPower,dir,n,pos);
    if(s.pvPower) {
        const float pitchRay=dir.y+.08f*dir.x;
        const float wash=lobef((pitchRay-.02f)/.256f);
        const float band=lobef((pitchRay-.117f)/.123f);
        const float narrow=lobef((pitchRay-.207f)/.031f);
        const float side=lobef((dir.x+.059f)/.174f);
        const float reflection=(.8f*wash+2.9f*band+.66f*narrow)*(.52f+.48f*side);
        skyPower=skyPower*.58f+sky*(reflection*ramp(.68f,.9f,n.z));
    }
    if(s.jvmPower) {
        const float axial=ramp(.1f,.76f,n.z);
        // Follow a single overhead strip across the full pitch. Two
        // separate cards would exchange dominance around the detent.
        const float arc=(dir.y-.003f+.034f*dir.x)/.079f;
        const float line=1.f-ramp(.739f,1.171f,std::abs(arc));
        const float soft=lobef((dir.y-.018f)/.225f);
        const float width=1.f-.54f*ramp(.092f,.24f,std::abs(dir.x));
        const float flux=10.4f+15.2f*ramp(40,-43,pos.y);
        skyPower=skyPower*.37f+V{1.f,.936f,.891f}*((flux*line+1.23f*soft)*axial*width);
    }
    if(s.channelKey) {
        skyPower+=sky*((.168f+.413f*lobef((dir.x+.061f)/.169f))*ramp(.3f,.923f,dir.z));
        lit+=V{.017f,.0123f,.0092f}*ramp(.62f,-.54f,n.y);
        skyPower+=sky*((.19f+1.93f*lobef((n.y-.413f)/.113f))*ramp(.08f,.654f,n.y));
    }
    if(s.anodised) {
        const float returnLight=lobef((dir.x+.375f)/.22f)+.53f*lobef((dir.x-.517f)/.105f);
        const float wall=ramp(.42f,-.5f,dir.z);
        skyPower+=V{.538f,.442f,.316f}*((.033f+.17f*returnLight)*wall);
        if(s.metal<.5f)skyPower=skyPower*.76f+sky*(.17f*lobef((dir.x+.41f)/.13f)*wall);
    }
    if(s.actuator && s.metal>.3f) {
        const float front=ramp(.71f,-.42f,dir.z);
        const float whiteCard=lobef((dir.x+.297f)/.179f)+.61f*lobef((dir.x-.52f)/.134f);
        const V reflection=V{.699f,.545f,.321f}*((.44f+.49f*whiteCard)*front);
        if(s.blackPanel){
            // The reflective stems sit above black powder coat. A pale
            // door frame and the table make their near side readable.
            const float edge=lobef((dir.x+.41f)/.089f)+.43f*lobef((dir.x-.61f)/.187f);
            skyPower+=V{.273f,.263f,.253f}*((.294f+whiteCard*.91f+.91f*edge)*front);
        } else skyPower+=reflection*ramp(18.f,66.f,pos.z);
    }
    if(s.shimmer && !s.inlay && !s.actuator) {
        // Rolled rim facing the light. The low-gloss cylinder sees the
        // narrow vertical bounce strip, the top sees a broad window.
        const float side=lobef((n.x+.51f)/.22f)+.41f*lobef((n.x-.656f)/.123f);
        const float window=lobef((dir.x+.32f)/.37f)*lobef((dir.y-.482f)/.34f);
        skyPower=skyPower*.65f+V{1.f,.965f,.914f}*
           (.079f*side*ramp(-.48f,-.89f,n.y)+1.34f*window*ramp(.16f,.74f,dir.z));
    }
    if(s.octave && !s.inlay) {
        // Narrow strip reflected by the draft bevel as the bar turns.
        const float side=lobef((dir.x+.485f)/.151f)*lobef((dir.y-.364f)/.266f);
        const float far=lobef((dir.y-.849f)/.084f)*lobef((dir.x+.11f)/.319f);
        skyPower+=sky*((side*2.71f+far*2.1f)*ramp(-.16f,.53f,dir.z));
    }
    if(s.driver && !s.inlay) {
        // White card reflected in the tapered black wall, with a warm
        // reflection from the curved ivory sheet on the underside.
        const float side=ramp(.66f,-.1f,dir.z);
        const float strip=lobef((dir.x+.32f)/.117f)+.53f*lobef((dir.x-.49f)/.146f);
        const float whiteCard=lobef((dir.x+.21f)/.44f)*ramp(.146f,.32f,dir.y);
        skyPower+=V{.871f,.764f,.596f}*((.029f+.182f*strip)*side);
        const float upper=ramp(.68f,.89f,dir.z);
        const float window=lobef((dir.x+.058f)/.077f)*lobef((dir.y-.17f)/.084f);
        const float lower=ramp(-.32f,-.89f,n.y);
        skyPower+=sky*((.94f*whiteCard+3.46f*window)*upper);
        skyPower=skyPower*(1-.39f*lower)+V{.11f,.107f,.097f}*(lower*lobef((n.x+.56f)/.159f));
    }
    if(s.silk>.01f) {
        // A broad diffused card reflected in the black cap. Sample the
        // reflected ray in camera space so the cap can turn underneath it.
        const float u=dir.x*.84f+dir.y*.54f;
        const float v=dir.y*.84f-dir.x*.54f;
        const float diffusion=lobef((u+.21f)/.46f)*lobef((v-.524f)/.32f);
        skyPower=skyPower*.76f+V{4.95f,5.1f,5.5f}*(diffusion*ramp(.28f,.8f,dir.z));
    }
    if(s.graphite) {
        // The tall, black MT-2 cap catches the top edge of the diffuser.
        // On the grooved wall only the narrow return cards are visible.
        const float frost=ramp(.71f,.986f,n.z);
        // The DIST shaft sits near the far edge of the key and sees a
        // narrow return on the right. Its broad reflection stays behind
        // the paint and moves with the normal, independent of the angle.
        const float box=s.dist?
            .79f*lobef((dir.x+.113f)/.283f)*ramp(.097f,.49f,dir.y-.24f*dir.x)
            +.33f*lobef((dir.x-.196f)/.169f)*ramp(.11f,.493f,dir.y):
            lobef((dir.x+.059f)/.342f)*ramp(.114f,.451f,dir.y);
        const float strip=lobef((dir.x+.326f)/.041f)+.57f*lobef((dir.x-.423f)/.059f);
        const V rimCard=V{.214f,.239f,.267f}*(.099f+1.15f*strip);
        skyPower=skyPower*(1-.82f*frost)+V{4.77f,5.1f,5.61f}*(box*frost)
            +rimCard*ramp(.28f,-.5f,dir.z);
        const float side=lobef((n.x+.49f)/.131f)+.538f*lobef((n.x-.483f)/.084f);
        skyPower+=V{.121f,.139f,.155f}*(side*ramp(-.38f,-.81f,n.y));
        if(s.dist) {
            skyPower+=V{.18f,.196f,.214f}*(lobef((n.x-.36f)/.085f)*ramp(-.42f,-.79f,n.y));
        }
        if(s.eqRing) {
            // Flat polished land under the centre cap. Keep the narrow
            // strip on its raised lips, never painted into the body.
            const float edge=lobef((n.z-.946f)/.021f);
            const float lip=lobef((n.z-.997f)/.036f);
            const float tall=lobef((pos.x+35.5f+.19f*pos.y)/28.f);
            const float returnCard=ramp(.31f,-.69f,n.y)*lobef((n.x+.21f)/.185f);
            skyPower=skyPower*(1.f-.61f*lip)+V{.932f,1.f,1.093f}*
                (edge*(.23f+1.53f*tall)+.81f*tall*lip+.35f*returnCard);
        }
    }
    if(s.ochre && !s.inlay && s.metal<.15f) {
        // Low grazing light on the rolled front of the cap and the skirt.
        // Use the reflected direction to keep the strip on the studio side.
        const float card=lobef((dir.y-.122f+dir.x*.29f)/.077f)*
            lobef((dir.x+.069f)/.283f)*ramp(.8f,.983f,dir.z);
        const float edgeCard=lobef((dir.x-.49f)/.124f)*lobef((dir.y+.83f)/.131f);
        skyPower+=V{1.15f,1.128f,1.061f}*(card*2.6f+edgeCard*1.25f);
    }
    if(s.compact && dir.z<.22f && !s.inlay) {
        // Lacquer reflected in the cylindrical grip below the insert.
        float bounce=ramp(.22f,-.5f,dir.z)*ramp(-2,19,pos.z);
        const float window=.071f+.517f*lobef((dir.x+.29f)/.185f)+.35f*lobef((dir.x-.51f)/.29f);
        const V enamel=s.ochre?V{.429f,.272f,.025f}:V{.323f,.052f,.015f};
        skyPower+=enamel*(window*bounce*(.36f+.64f*ramp(64,124,pos.z)));
    }
    if(s.lathe>.001f){
        V p=pos;
        V spoke=V{p.x,p.y,0}/std::max(.01f,radius(p));
        float k=spoke.dot(key);
        float f=spoke.dot(fill);
        float b=spoke.dot(rim);
        float flare=.58f*lobef((std::abs(k)-.790f)/.037f)+.21f*lobef((k-.76f)/.14f);
        float returnCard=.36f*lobef((std::abs(f)-.895f)/.029f)+.145f*lobef((b-.77f)/.22f);
        float even=.12f+.118f*ramp(-32,53,p.y)+.03f*spoke.x;
        V radial=sky*(.54f*flare+even)+tungsten*(.62f*returnCard+.46f*flare);
        if(s.compact){
            // The smaller LEVEL knob sits lower on the curved diffusion
            // panel. The milled disc stays in that light as the body turns.
            const float sector=s.position.z>135?spoke.x*.302f+spoke.y*.953f
                                               :spoke.x*.441f+spoke.y*.898f;
            const float dark=lobef(sector/.328f);
            const float broad=lobef((std::abs(sector)-.935f)/.46f);
            const float thin=lobef((sector+.282f)/.043f);
            const V brushed=V{1.f,.994f,.985f}*(.497f+.213f*broad-.156f*dark+.084f*thin);
            radial=radial*.215f+brushed;
            if(s.ochre) {
                const float arc=spoke.x*.136f+spoke.y*.991f;
                radial=radial*.75f+white*(.147f+.197f*broad-.224f*lobef(arc/.432f));
            }
        }
        if(s.anodised) {
            // Light across concentric turning marks. Keep the two large
            // windows in camera space as the black index passes between them.
            const float across=spoke.x*.132f+spoke.y*.991f;
            const float soft=lobef(across/.495f);
            const float wide=lobef((std::abs(across)-.984f)/.247f);
            const float strip=lobef((across+.571f)/.084f);
            const float top=lobef((spoke.x+.141f)/.311f)*ramp(-.25f,.76f,spoke.y);
            const float trace=lobef((across-.704f)/.067f)+.61f*lobef((across+.872f)/.043f);
            const float lumen=.385f+.892f*wide-.351f*soft+.149f*strip+.51f*top+.19f*trace;
            radial=radial*.414f+white*lumen;
        }
        if(s.travel>0.f){
            float t=s.travel;
            V gold{1.035f,.965f,.9f};
            V bounce=gold*lobef((spoke.x*.65f-spoke.y*.76f+.12f)/.43f);
            float side=lobef((spoke.y+.07f)/.29f)+.43f*lobef((spoke.x+.21f)/.17f);
            if(s.rightOctave){
                // The right switch sees the soft box across the length of the enclosure.
                const float arc=spoke.x*.79f+spoke.y*.613f;
                bounce=gold*lobef((spoke.x*.27f-spoke.y*.96f+.09f)/.39f);
                side=1.36f*lobef((arc-.061f)/.23f)+.36f*lobef((spoke.y-.124f)/.19f);
                radial=radial*.67f+sky*(.16f+.28f*lobef((spoke.x+.672f)/.146f));
            }
            radial=(radial*.27f+bounce*.38f+white*(.258f+.16f*side))*(.599f+.47f*t);
            if(s.shimmer) {
                // Both caps share a broad overhead source. Resolve the
                // machined circle as it sinks into its own fixed collar.
                const float arc=s.rightOctave?spoke.x*.65f+spoke.y*.76f:spoke.x*.77f+spoke.y*.638f;
                const float strip=lobef((arc+.106f)/.479f);
                const float reflection=lobef((spoke.y-.83f)/.37f)*ramp(.42f,-.2f,spoke.x);
                const float light=(.102f+.318f*strip+.461f*reflection)*(.64f+.37f*t);
                radial=radial*.256f+gold*light;
            }
        }
        if(s.jcDial)radial=jc120::aluminium(spoke,pos);
        if(s.tsLean)radial=ts9::insert(spoke,p,s.tsOffset);
        skyPower=mix(skyPower,radial,s.lathe);
    }
    V spec=skyPower*s.spec*(mix(fresnel,1.f,s.metal)*s.gloss);
    spec=spec*((1-s.occluded*.959f)*std::min(1.f,.15f+1.15f*ao)*ground);
    if(s.vhDial&&s.metal<.5f&&s.occluded>0.f){
        // A grazing ray from the lower wall bounces off the shiny
        // black skirt first, then sees the diffuser at the far side.
        const float side=ramp(.23f,.025f,std::abs(n.z))*ramp(41.f,63.f,pos.z);
        const float u=pos.z+.31f*pos.x+12.f*n.x;
        const float card=ramp(78.f,91.f,u)*ramp(153.f,142.f,u);
        const float keyCard=lobef((n.x+.49f)/.38f)+.53f*lobef((n.x-.59f)/.4f);
        spec+=sky*(side*ao*(.008f+.12f*card*keyCard));
    }
    V glint=white*(s.polish*sq(std::max(0.f,n.dot(key)))*(.23f+.77f*facing));
    float visibility=(1-.19f*power5(1-facing))*s.keyAccess;
    V broad=s.spec*(s.metal*s.gloss*ao*ground*(.069f+.105f*ramp(-80,85,pos.y)));
    broad=lo(spec*.86f,broad);
    V index=s.ink*(ao*ground*visibility*(.39f+.67f*diffuse))+white*.003f;
    // The white coating on the low ring catches the fill even in the
    // shadow of the upper cap. Keep its silhouette legible at the stops.
    if(s.eqRing&&s.inlay)index+=s.ink*(.16f*ramp(.69f,-.79f,pos.y/90.f));
    if(s.powerSpear&&s.inlay)index+=s.ink*.18f;
    if(s.tcKnob && s.inlay)index+=s.ink*(.11f+.117f*facing);
    if(s.markV&&s.inlay)index+=s.ink*(.19f+.072f*facing);
    if(s.vhDial&&s.inlay)index+=s.ink*(.19f+.095f*facing);
    return {(lit+broad)*visibility,(spec+glint-broad)*visibility,index};
}
} // namespace studio

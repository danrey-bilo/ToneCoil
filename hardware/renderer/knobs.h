#pragma once
// The neck, crown and cap have different tooling. The shaft is (0,0), never
// the midpoint of the visible bounds. z = 0 is the plane of the faceplate.
namespace studio {
struct Tooling {
    int teeth;
    float depth, radius, height, cap, dish, taper;
    M wall, insert;
};

inline Tooling tooling(Model id) {
    switch (id) {
        //                       cuts depth radius height cap dish taper  mould           face
        case Model::Hearth:     return {36, 2.8f, 82, 102, 69, 3.8f, 2.8f, M::Bakelite, M::Enamel};
        case Model::Jazz:       return {22, 7.8f, 76, 91, 60, .7f, 3.8f, M::Bakelite, M::Silver};
        case Model::Jet:        return {10, 14, 89, 84, 55, 2.2f, 4.1f, M::Rubber, M::Carbon};
        case Model::Dielectric: return {32, 4, 86, 96, 65, 1.4f, 3, M::Fluted, M::Slate};
        case Model::Ribbed:     return {16, 9.5f, 85, 96, 59, .5f, .8f, M::Fluted, M::Carbon};
        case Model::Speed:      return {28, 4, 64, 106, 52, 4, 1.6f, M::Enamel, M::Bakelite};
        case Model::Ocean:      return {60, 3, 89, 87, 77, 1, 2.3f, M::Gunmetal, M::Slate};
        case Model::Cream:      return {9, 15.f, 78, 96, 47, .8f, 4, M::Ivory, M::Pearl};
        case Model::Radio:      return {48, 5.5f, 92.7f, 108, 78, 1.f, 4.7f, M::Ivory, M::Ivory};
        // The Mark's black press-fit cap sits almost flush in its rim.
        case Model::Skirted:    return {28, 3.75f, 51, 105, 40, 5.3f, 1.37f, M::Bakelite, M::Enamel};
        case Model::Band:       return {44, 5, 90, 43, 69, 1, 1, M::Fluted, M::Rubber};
        case Model::Inner:      return {16, 7, 86, 94, 65, 4.3f, 2.8f, M::Rubber, M::Carbon};
        default: throw std::invalid_argument("No cutting profile");
    }
}

inline void moulding(Scene& scene, Model id) {
    const auto [teeth,depth,r,height,cap,dish,taper,wall,insert]=tooling(id);
    // One-piece fluted radio knob. The dark inlay crosses the shoulder,
    // down a flat between two longitudinal grooves. There is no separate skirt.
    if(id==Model::Radio) {
        const auto channel=[=](float t,float z){
            const float flute=.5f-.5f*cosf(teeth*t);
            return smooth(flute)*(.624f+.203f*flute);
        };
        lathe(scene,M::Ivory,{
            {0,3.8f},{85.3f,3.8f},{89.5f,4.2f,2.f},{91.9f,5.2f,4.6f},{92.6f,6.6f,5.32f},
            {92.7f,9.1f,5.45f},{91.6f,38.2f,5.5f},{89.35f,87.6f,5.5f},
            {88.59f,102.2f,5.5f},{88.1f,105.6f,5.28f},{87.5f,107.8f,4.98f},{86.9f,108.65f,4.53f},
            {86.35f,109.07f,4.1f},{85.35f,109.37f,3.54f},{84.5f,109.6f,3.04f},{83.55f,109.75f,2.4f},
            {82,109.92f,1.66f},{80,110,.51f},{77.8f,110.07f},{76,110.13f},{68,110.35f},
            {58,110.59f},{49,110.77f},{36,110.88f},{22,110.95f},{0,111}},
            channel,unchanged,teeth*20);
        return;
    }
    const bool cream=id==Model::Cream;
    const bool thinSkirt=id==Model::Band||id==Model::Ocean||id==Model::Ribbed||id==Model::Hearth;
    if (id==Model::Skirted)
        // A wide, gently tapered printing surface, with a returned rim.
        turned(scene,M::Bakelite,{{0,2},{88,2},{91,2.4f},{92.6f,4.2f},
            {92.5f,7.65f},{92,9.3f},{91,10.05f},{89,10.55f},{85,11.74f},
            {76,14.4f},{66,17.1f},{59,18.9f},{53,19.5f},{0,19.5f}});
    else if (thinSkirt)
        turned(scene,M::Carbon,{{0,1},{87,1},{91,3},{92.6f,4.7f},{92,7},{90,8},{83,10},{72,12},{0,12}});
    else
        skirt(scene,1,cream?M::Ivory:(id==Model::Jet ? M::Rubber : M::Bakelite));
    const auto mill=[=](float t,float z) {
        float v=.5f-.5f*cosf(teeth*t);
        if (teeth<18) return smooth(v)*(.47f+.53f*v);
        float burr=.023f*cosf(.16f*z+t*teeth*3);
        return ramp(.06f,.94f,v)+burr;
    };
    float q=r-taper;
    auto d=[&](float k) {return std::max(0.f,depth-k);};
    float b=thinSkirt?9.f:18.f;
    float h=height;
    // A fluted wall with a rolled edge, then a concentric recess. There is a
    // small air gap between the insert and mould on the shoulder only.
    lathe(scene,wall,{{0,b},{r-depth-4,b},{r-2,b+.2f,d(1.7f)},{r-.5f,b+1,d(.6f)},
        {r,b+2.2f,depth},{r,b+5,depth},{r-.5f*taper,.5f*(h+b),depth},{q,h-10,depth},
        {q-.12f,h-6,d(.2f)},{q-.57f,h-4,d(.5f)},{q-1.6f,h-2.45f,d(1)},
        {q-3,h-1.4f,d(1.8f)},{q-5,h-.72f,d(3.2f)},{q-7,h-.3f,d(4.4f)},
        {cap+2.6f,h,d(13.8f)},{cap+1.6f,h-.14f},{cap+1.15f,h-.57f},
        {cap+.86f,h-1.7f},{cap+.84f,h-3.3f},{cap,.0f+h-4.1f},{0,h-4.1f}},mill,unchanged,
        std::max(640,teeth*18));
    float face=h+2.55f;
    turned(scene,insert,{{0,h-3.5f},{cap-2,h-3.5f},{cap-.44f,h-2.9f},{cap,h-1.8f},
        {cap,h-.4f},{cap-.2f,h+.33f},{cap-.68f,h+.98f},{cap-1.4f,h+1.64f},
        {cap-2.4f,h+2.24f},{cap-3.5f,face},{cap-4.6f,face+.08f},{cap-5.3f,face-.05f},
        {cap-5.9f,face-.55f},{cap-6.5f,face-.59f},{cap-7,face-.16f},{cap-7.6f,face},
        {cap-9,face+.15f*dish},{.74f*cap,face+.31f*dish},{.54f*cap,face+.63f*dish},
        {.35f*cap,face+.85f*dish},{.19f*cap,face+.96f*dish},{0,face+dish}});
    if (id==Model::Dielectric || id==Model::Ocean) {
        float rim=id==Model::Dielectric?19.f:2.6f;
        float start=id==Model::Dielectric?12.f:cap-6.7f;
        turned(scene,id==Model::Dielectric ? M::Bakelite : M::Steel,{{start,face+.03f},
            {start+rim,face+.03f},{start+rim-.2f,face+1},{start+rim-1.1f,face+1.45f},
            {start+2.4f,face+1.54f},{start+1,face+1.43f},{start+.3f,face+.98f},
            {start,face+.03f}});
    }
}

// Scaled sections of the two thermoset handles. The round lower
// skirt, nose and tail are separate volumes, with a mould seam and draft.
inline void selector(Scene& scene,Model id) {
    bool paddle=id==Model::Paddle, spear=id==Model::Spear;
    if (spear) skirt(scene,2);
    else {
        const float k=paddle?65.6f:79.f;
        turned(scene,M::Bakelite,{{0,1},{k-4,1},{k-1,2.4f},{k,4.7f},{k,9},{k-.85f,11},
            {k-1.85f,12},{k-2.15f,13.7f},{k-2.21f,19},{k-3.8f,22},
            {k-7,24},{k-12,25.9f},{k-21,27},{k-28,28},{0,28.5f}});
    }
    const float width=paddle?31.2f:(spear?47.f:22.3f);
    const float length=paddle?108.4f:(spear?107.f:125.f);
    constexpr float slices[][5]={
       {-1,0,49,49,.8f},{-.995f,.47f,31,71,.68f},{-.98f,.77f,19,78,.58f},
       {-.932f,.96f,15,84,.41f},{-.83f,1,14,86,.37f},{-.69f,1.005f,14,87,.37f},
       {-.52f,1,14,88,.385f},{-.28f,.99f,14,89,.38f},{0,.983f,14,90,.37f},
       {.28f,.96f,15,91,.38f},{.48f,.915f,16,91,.39f},{.63f,.857f,17,90,.4f},
       {.77f,.8f,18,88.8f,.42f},{.9f,.71f,20,86.9f,.43f},{.965f,.53f,25,83.8f,.46f},
       {.99f,.32f,32,76.8f,.57f},{1,0,54,54,.85f}
    };
    const int steps=6,n=int(std::size(slices));
    surface(scene,(n-1)*steps+1,224,[&](int row,float theta){
        const int i=std::min(n-2,row/steps);
        auto eval=[&](int k) {
            return curve(slices[std::max(0,i-1)][k],slices[i][k],slices[i+1][k],
                         slices[std::min(i+2,n-1)][k],float(row-i*steps)/steps);
        };
        float a=eval(0),w=eval(1)*width,y=length*a;
        float bottom=eval(2),top=eval(3),e=eval(4);
        if (spear) {
            w*=1.08f-.93f*ramp(.11f,1.f,a);
            top-=ramp(-.1f,1.f,a)*47;
            bottom-=4*ramp(.71f,1.f,a);
        } else if (paddle) {
            // DR103 moulding. A radiused, rectangular heel and a tapered
            // pointer with a continuous black lip on both sides of the paint.
            const float taper=ramp(-.51f,.91f,a);
            w*=1.08f-.746f*taper+.041f*ramp(.69f,.99f,a);
            y*=1.098f-.114f*ramp(-.2f,.37f,a);
            top+=10.f-26.f*ramp(-.24f,.94f,a)-3.f*ramp(-.61f,-.89f,a);
            bottom+=23.5f*ramp(-.13f,.61f,a);
            e=.355f+.226f*taper;
        }
        float x=signedPower(sinf(theta),e),z=signedPower(cosf(theta),e);
        float height=mix(bottom,top,.5f+.5f*z)-sq(x)*3.1f*ramp(.5f,1.f,z);
        return V{w*x*(.97f-.13f*z),y,height};
    },[&](int){return paddle ? M::Enamel : M::Wing;},-1);
}

// BOSS DS-1 and OD-1. The outer controls have a glossy flared base with seven
// concave finger pockets. LEVEL has a much smaller cylindrical barrel and
// grip ribs. Both turned inserts have nearly the same *physical* diameter.
inline void compactDial(Scene& scene,bool level) {
    const float top=level?154.f:120.f;
    const float insert=level?68.5f:48.6f;
    if(level) {
        turned(scene,M::Bakelite,{{0,2},{63,2},{75,2},{77,4},{78,9},{78,27},{76,29},{0,29}});
        auto rib=[](float t,float) {
            const float c=std::cos(16*t);
            return .5f-.5f*std::tanh(3.14f*(c+.19f));
        };
        lathe(scene,M::Fluted,{{0,17},{76,17},{83,18,3},{87,19,6},{90.5f,22,10.5f},
            {91.5f,26,10.5f},{91.6f,37,11},{91,130,10.7f},{90.5f,145,10.5f},
            {90,149,10.1f},{88.6f,151,9.3f},{86.9f,152,8.2f},{84,153,5.9f},
            {79,153.6f,2},{76,154},{72,154},{70.2f,153.3f},{69.5f,152},
            {69.5f,148},{0,148}},rib,unchanged,16*44);
    } else {
        turned(scene,M::Bakelite,{{0,2},{82.5f,2},{89,2.1f},{91,3},{92,4.8f},
            {92.4f,6.6f},{92,9.1f},{90.5f,11.8f},{87.6f,16.3f},{84,21.6f},
            {81.7f,25.9f},{79.2f,30.2f},{75.5f,33.2f},{70,35.6f},{0,36}});
        // A circular cutter leaves a short flat land aligned with the index.
        auto pocket=[](float t,float) {
            const float a=std::abs(std::remainder(t,tau/7.f));
            const float q=std::max(0.f,(tau/14.f-a)/.304f);
            const float k=1.f-q*q;
            return k<=0?0.f:(k<.095f?k*k*(21.05263f-110.80332f*k):k);
        };
        lathe(scene,M::Fluted,{{0,19},{66,19},{74.6f,20.3f,4.8f},{77.8f,23,7.3f},
            {79.2f,26.8f,9.5f},{79.7f,30.2f,10.75f},{79.8f,39,11.2f},
            {79.6f,105,11.15f},{79.55f,114,11.1f},{79.3f,116,11.06f},
            {78.95f,117.7f,11.04f},{78.3f,118.85f,11.01f},{77.3f,119.54f,10.96f},
            {75.9f,119.9f,10.8f},{74.4f,120,10.43f},{61,120.23f},
            {52,120.2f},{50.25f,119.9f},{49.45f,119.32f},{49.12f,118.6f},
            {49.1f,115},{0,115}},pocket,unchanged,7*96);
    }
    const float r=insert;
    turned(scene,M::Silver,{{0,top-4.1f},{r-1,top-4.1f},{r-.12f,top-3.8f},
        {r,top-3.4f},{r,top-1.9f},{r-.19f,top-1.4f},{r-.7f,top-1.02f},
        {r-1.4f,top-.9f},{r-2,top-.88f},{.4f*r,top-.92f},{0,top-.94f}},448);
}

// MT-2. The two floor-level collars and their upper knobs are separate
// bodies on a common projected axis. Only the collar carries the low mark.
// The centre section is open down to its own black plastic socket.
inline void eqKnob(Scene& scene,Model model) {
    const bool collar=model==Model::Band, small=model==Model::Inner;
    const int ribs=small?24:collar?36:32;
    auto notch=[=](float theta,float){
        float cut=.5f-.5f*cosf(ribs*theta);
        return ramp(.08f,.96f,cut)*(.7f+.3f*cut);
    };
    if (collar) {
        lathe(scene,M::Fluted,{{0,1},{74,1},{82,2},{86,3.8f},{87.28f,6},
            {86.75f,14},{86.12f,19},{86.3f,25},{87.f,29},
            {89,31.2f,.34f},{90.3f,33,1.9f},{91,35,3.93f},
            {90.6f,37,4.6f},{89.75f,68,4.72f},{89.5f,71,4.62f},
            {89.21f,73,4.32f},{88.95f,74.5f,3.91f},{88.31f,75.4f,3.4f},
            {86.6f,75.81f,1.91f},{84.5f,75.95f,.6f},{83.4f,76},{82.7f,76.025f},
            {66,76.21f},{63.1f,76.2f},{62.2f,76.08f},{61.56f,75.48f},
            {61.23f,74.87f},{60.88f,73.15f},{60.63f,64.f},{58.3f,59.f},{0,59.f}},
            notch,unchanged,ribs*14);
        return;
    }
    const float h=small?115.f:160.f;
    const float step=small?57.f:51.f;
    lathe(scene,M::Fluted,{{0,1},{73,1},{81,1.5f},{85.1f,2.4f},{86.6f,5},
        {86.9f,10},{86.85f,18},{85.4f,h-step-4},{85.26f,h-step-2.3f},
        {85.1f,h-step-1.6f},{85,h-step-1.2f,.55f},{86.42f,h-step,2.71f},
        {87.26f,h-step+2.6f,4.9f},{87.14f,h-step+4.4f,5.17f},
        {86.43f,h-9,5.35f},{86.16f,h-7,5.12f},{85.76f,h-5.8f,4.54f},
        {84.64f,h-4.9f,3.41f},{83.06f,h-4.2f,1.94f},{81.41f,h-3.86f,.64f},
        {79.7f,h-3.58f,.07f},{76,h-3.2f},{67,h-2.5f},{55,h-1.69f},
        {40,h-.89f},{26,h-.39f},{12,h-.08f},{0,h}},
        notch,unchanged,ribs*14);
}

inline void studioDial(Scene& scene, Model id) {
    if (id==Model::Spear||id==Model::Paddle) selector(scene,id);
    else moulding(scene,id);
}
} // namespace studio

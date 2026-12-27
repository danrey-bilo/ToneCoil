#pragma once
namespace studio {
// Thumb grip from the original 5150 family. The projection is a single
// moulding with a square heel. The small bulb that clears the pot does not
// have a circular skirt. A cross section along the crest gives the front
// sweep of the pointer, and a second one gives its footprint on the panel.
namespace pv {
inline float trench(float x,float y) {
    const float start=std::max(0.f,37.f-y);
    return 5.51f-.64f*ramp(69,118,y)-sqrtf(x*x+start*start);
}

inline void pointer(Scene& scene){
    // axis, width at the foot and flat, height, fillet reach, crown form
    static constexpr float series[][6]={
        {-96,0,0,4,.02f,0}, {-95.8f,19,.4f,7,.05f,0},
        {-95.33f,26.8f,3,14,.18f,.15f}, {-94.4f,28.2f,9,24,.24f,.2f},
        {-92,28.9f,16,45,.29f,.22f}, {-87,28.5f,19.5f,86,.52f,.45f},
        {-84.7f,28.4f,20.2f,109,.72f,.66f}, {-83.3f,28.3f,20.8f,115.9f,.8f,.78f},
        {-81,28.3f,21.5f,118,.8f,.86f}, {-77,28.4f,21.8f,118.6f,.82f,.9f},
        {-67,29.3f,22.3f,118.85f,.85f,.97f},
        {-57,32.4f,22.8f,119.18f,.875f,1}, {-47,38.5f,23.1f,119.5f,.88f,1},
        {-38,45.3f,23.35f,119.78f,.89f,1}, {-28,51.25f,23.55f,120.f,.893f,1},
        {-16,55.3f,23.8f,120.4f,.898f,1}, {-2,57.4f,23.8f,121.2f,.9f,1},
        {12,56.8f,23.6f,122.4f,.903f,1}, {23,54.35f,23.1f,122.9f,.91f,1},
        {32,51.35f,22.1f,121.6f,.92f,1}, {42,46.6f,21.1f,117.7f,.92f,1},
        {54,39.6f,19.3f,110.8f,.93f,1}, {64,33.05f,17.9f,103.1f,.935f,1},
        {74,27.34f,16.3f,93.f,.946f,1}, {84,22.7f,14.55f,81.f,.952f,1},
        {94,18.3f,12.72f,67.f,.948f,1}, {103,14.8f,11.44f,51.25f,.936f,1},
        {111,12.1f,10.06f,35.8f,.912f,.89f}, {116,10.6f,9.3f,24.7f,.881f,.77f},
        {119,9.91f,8.7f,16.5f,.77f,.65f},{121,9.05f,7.8f,10,.64f,.52f},
        {122.1f,7.7f,6.17f,6.3f,.54f,.36f}, {122.5f,0,0,4,.4f,0}
    };
    constexpr int steps=4,count=int(std::size(series));
    // Forty-eight points along the top face, then a short bevel and
    // a cubic side wall blending the bulb into the heel.
    constexpr int half=108;
    surface(scene,(count-1)*steps+1,2*half,[](int row,float theta){
        const int i=std::min(row/steps,count-2);
        auto eval=[&](int k){
            return curve(series[std::max(0,i-1)][k],series[i][k],series[i+1][k],
                         series[std::min(count-1,i+2)][k],float(row-steps*i)/steps);
        };
        const float y=eval(0);
        // Keep the 218.5-unit span intact. The broad shoulder tapers back
        // into a nearly straight heel. The white recess keeps its own width.
        const float neck=ramp(55.f,118.f,y);
        const float foot=1.139f+.061f*ramp(-82.f,-31.f,y)-.194f*neck;
        const float b=std::max(0.f,eval(1)*foot),w=std::max(0.f,eval(2)*(1.13f-.129f*neck));
        const float z0=3.63f,h=std::max(z0,eval(3)),z1=eval(4),m=eval(5);
        const int j=int(std::round(theta*(2*half/tau)));
        const int l=std::min(j,2*half-j);
        float x,z;
        const float roll=(2.65f-.45f*neck)*m;
        const float arch=(2.32f+.31f*ramp(-13,62,y)-.44f*neck)*m;
        if(l<=48){
            const float a=l/48.f;
            x=w*a;
            z=h-arch*a*a;
            const float cut=trench(x,y);
            z-=1.73f*ramp(-1.3f,1.f,cut)*ramp(121,113,y);
        } else if(l<=56){
            const float t=(l-48)*.125f;
            x=w+roll*sinf(1.34f*t);
            z=h-arch-roll*(1-cosf(1.34f*t)+.18f*t);
        } else if(l<=100){
            const float a=(l-56)/44.f,t=1.f-a;
            const float top=w+.97348f*roll;
            const float d=std::max(0.f,b-top);
            const float peak=h-arch-.95125f*roll;
            const float mixx=ramp(1.3f,20.f,d);
            const float mid=top+(b-top)*(.29f+.494f*mixx);
            x=t*t*t*top+3*t*t*a*mid+3*t*a*a*(b+.022f*d)+a*a*a*b;
            z=z0+(peak-z0)*(t*t*t+3*t*t*a*mix(.617f,z1-.065f,mixx)+3*t*a*a*.36f);
            // The slightly pinched sides of the tool just behind the ball.
            x-=m*1.72f*lobef((y+53.f)/18.f)*sq(sinf(t*3.14159265f));
        } else {
            const float t=(l-100)/8.f;
            x=b*(1-t*t);z=z0-.71f*sinf(t*1.57f);
        }
        return V{j>half?-x:x,y,z};
    },[](int){return M::Wing;},-1);
}

// Square latching push switch. A long stem rises proud of the brushed metal.
// The cap is tapered, including the slight injection draft on the four faces.
inline void channelKey(Scene& scene,float pose){
    const float top=120.f-101.f*pose;
    const float body=1-.094f*pose;
    const std::vector<Ring> section{
        {0,.45f},{84,.45f},{104,.45f},{107,1.5f},{107,2.4f},
        {106.6f,top-12.5f},{106.4f,top-9.f},{105.6f,top-6.74f},
        {104.1f,top-4.2f},{101.9f,top-2.8f},{99.f,top-1.6f},
        {94.6f,top-1.23f},{84,top-1.08f},{70,top-.91f},
        {56,top-.72f},{42,top-.51f},{28,top-.32f},{14,top-.12f},{0,top}
    };
    surface(scene,int(section.size()),256,[&](int i,float t){
        const auto [r,z,d]=section[i];
        const float u=sinf(t),v=cosf(t);
        const float k=body*r*std::pow(std::pow(u,20.f)+std::pow(v,20.f),-1.f/20.f);
        return V{u*k-.094f*z,v*k,z};
    },[](int){return M::Ivory;});
}

// The gently concave black rocker sits in a stationary panel escutcheon.
// Pivot and arc are those of the shared rocker, with a rounder upper lip.
inline void mains(Scene& scene,float pose){
    std::vector<Ring> section={{0,-13},{.92f,-13},{.987f,-7},{1,4},{1,18},
        {1.f,33},{.9991f,36.64f},{.997f,38.52f},{.991f,40.5f},
        {.983f,41.8f},{.974f,42.4f},{.951f,42.98f},{.945f,43.f}};
    for(int j=94;j>=0;--j) section.push_back({j*.01f,43});
    const float pitch=(pose-.5f)*.535f;
    surface(scene,int(section.size()),224,[&](int i,float t){
        const auto [r,z,d]=section[i];
        const float u=sinf(t),v=cosf(t);
        const float k=r*std::pow(std::pow(u,24.f)+std::pow(v,24.f),-1.f/24.f);
        const float x=k*u,y=k*v;
        const float crown=(17.15f*y*y+.97f*sq(y*y)-2.7f*x*x)*ramp(-12,33,z);
        return V{86.f*x,119.f*y,z-13.f+crown}.pitch(pitch)+V{0,0,13};
    },[](int){return M::Mould;});
}
} // namespace pv
} // namespace studio

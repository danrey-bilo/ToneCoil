// Build with MSVC /std:c++20 /O2 /EHsc /fp:fast /openmp, or g++ -std=c++20 -O3 -fopenmp.
// Each frame contains four RGBA squares in order (cast, body, index, specular).
// Geometry stays in object space so the browser can interpolate light without
// cross-fading different pointer positions.
#include "light.h"
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <thread>
#include <omp.h>

namespace studio {
constexpr int directions=48;
constexpr float span=384;
constexpr float start=-135.f, stop=135.f;
using Azimuth=std::array<float,directions>;
struct Ground {
    int width;
    float spread;
    std::vector<Azimuth> field;
    Ground(int w,float k):width(w),spread(k),field(w*w){}
    void sample(const Scene& scene,int samples,bool raisedHandle=false,float coveredRadius=61.f) {
        const int steps=directions;
        std::array<V,directions> arcs{};
        for(int i=0;i<steps;i++) arcs[i]={sinf(i*tau/steps),cosf(i*tau/steps),0};
        const auto w=width;
        // Project a finite, diffused key through the complete geometry. Ground
        // samples include the open space below the projecting beak and heel.
        #pragma omp parallel for schedule(dynamic,2)
        for(int y=0;y<w;y++)for(int x=0;x<w;x++){
            int index=y*w+x;
            V p{((x+.5f)/w-.5f)*span,(.5f-(y+.5f)/w)*span,.001f};
            float r=radius(p);
            auto& profile=field[index];
            if(r>span*.49f)continue;
            if(r<coveredRadius){profile.fill(1);continue;}
            // A high bat can cross the same screen ray as empty board.
            // Only the nut seals all light paths underneath it.
            if(scene.blocked(p,up,raisedHandle?41.f:400.f)) { profile.fill(1); continue; }
            for(int j=0;j<steps;j++) {
                V dir=arcs[j];
                if(dir.dot(p)>25.f && (!raisedHandle || r>155.f)){profile[j]=0;continue;}
                float blocked=0, sum=0;
                float shift=random(index*107u+uint32_t(j)*71u);
                for(int l=0;l<samples;l++){
                    float a=(l+.19f+.62f*shift)/samples;
                    float t=(.012f+1.27f*a)*spread;
                    float weight=lobef((a-.417f)/.243f)+.18f*lobef((a-.05f)/.155f)+.91f*lobef((a-.506f)/.076f);
                    if(scene.blocked(p,up+dir*t))blocked+=weight;
                    sum+=weight;
                }
                profile[j]=blocked/sum;
            }
        }
        // Filter illumination only. The antialiased edge of the material is untouched.
        auto copy=field;
        for(int y=1;y<w-1;y++)for(int x=1;x<w-1;x++){
            int p=y*w+x;
            for(int i=0;i<directions;i++){
                field[p][i]=(copy[p][i]*8+2*(copy[p-1][i]+copy[p+1][i]+copy[p-w][i]+copy[p+w][i])+
                    copy[p+w+1][i]+copy[p+w-1][i]+copy[p-w+1][i]+copy[p-w-1][i])*.05f;
            }
        }
    }
    std::vector<float> forAngle(Orientation rot,Model model) const {
        Azimuth weights{};
        float sum=0.f;
        for(int i=0;i<directions;i++){
            V d=rot({sinf(i*tau/directions),cosf(i*tau/directions),0});
            float a=model==Model::CompactDist?d.dot({-.76878f,.63951f,0}):d.dot({-.60971f,.79262f,0});
            float b=d.dot({.964f,.266f,0});
            float c=d.dot({-.378f,-.925f,0});
            weights[i]=.047f+1.68f*ramp(.749f,.985f,a)+1.4f*ramp(.961f,.998f,a)+
                .332f*ramp(.82f,.998f,b)+.076f*ramp(.77f,1.f,c);
            sum+=weights[i];
        }
        std::vector<float> opacity(width*width);
        for(int y=0;y<width;y++)for(int x=0;x<width;x++){
            int cell=y*width+x;
            float occlusion=0;
            for(int j=0;j<directions;j++) occlusion+=weights[j]*field[cell][j];
            float r=span*sqrtf(sq((x+.5f)/width-.5f)+sq((y+.5f)/width-.5f));
            float skirt=model==Model::Vintage?88.3f:92.5f;
            if(model==Model::Crown)skirt=85.2f;
            if(model==Model::CaliforniaKnob)skirt=79.21f;
            if(ts9::dial(model))skirt=87.8f;
            if(model==Model::Rail)skirt=45.4f;
            if(model==Model::Bar)skirt=101.f;
            if(model==Model::V3Toggle)skirt=100.f;
            if(hiLever(model))skirt=110.f;
            if(model==Model::V3Power || model==Model::PowerAmber || model==Model::V3Slide)skirt=0;
            if(model==Model::Paddle)skirt=56.f;
            if(model==Model::Mini||model==Model::Cross)skirt=89;
            if(model==Model::Lever)skirt=108;
            if(markLever(model))skirt=101;
            if(model==Model::Jack || model==Model::V3Socket)skirt=114;
            if(model==Model::Din5)skirt=116;
            if(model==Model::Mains)skirt=96;
            if(model==Model::Phillips || model==Model::PvScrew)skirt=110;
            if(model==Model::Foot)skirt=119;
            if(model==Model::DriverFoot)skirt=117;
            if(octavePlunger(model))skirt=118;
            if(shimmerPlunger(model))skirt=112;
            if(model==Model::OctaveVoice)skirt=95;
            if(model==Model::Fader || model==Model::MarkFader || model==Model::Rocker || model==Model::Ruby || model==Model::JvmPower || model==Model::PvPower || model>=Model::KeyMetal)skirt=0;
            float gap=std::max(0.f,r-skirt);
            float contact=.48f*std::exp(-gap*.38f)+.233f*std::exp(-gap*.087f);
            float keyAlpha=.741f*occlusion/sum;
            opacity[cell]=(1-(1-keyAlpha)*(1-contact))*ramp(span*.49f,span*.406f,r);
        }
        return opacity;
    }
    float lookup(const std::vector<float>& values,float u,float v) const {
        float xx=std::clamp(u*width-.5f,0.f,width-1.001f);
        float yy=std::clamp(v*width-.5f,0.f,width-1.001f);
        int x=int(xx), y=int(yy), p=y*width+x;
        return mix(mix(values[p],values[p+1],xx-x),mix(values[p+width],values[p+width+1],xx-x),yy-y);
    }
};
struct Pixel { uint8_t r,g,b,a; };
inline uint8_t byte(float value) { return uint8_t(saturate(value)*255.f+.5f); }
inline float srgb(float v) {
    if(v>.72f) v=.72f+.28f*(1.f-1.f/(1.f+(v-.72f)/.28f));
    return v<=.0031308f?v*12.92f:1.055f*powf(v,1.f/2.4f)-.055f;
}
inline V gammaCorrect(V v){return {srgb(v.x),srgb(v.y),srgb(v.z)};}
inline Pixel layer(V color,float alpha=1) {
    return {byte(color.x),byte(color.y),byte(color.z),byte(alpha)};
}
inline float screenChannel(float diffuse,float total) {
    return saturate((total-diffuse)/std::max(.0001f,1.f-diffuse));
}
inline float profileTilt(Model m) {
    if (m>=Model::Crown && m<Model::Lever) {
        if(m==Model::Rail || m==Model::PowerSpear)return .072f;
        if(m==Model::TcKnob)return tripleCrown::tilt;
        if(m==Model::CaliforniaKnob)return california::tilt;
        if(ts9::dial(m))return ts9::tilt(m);
        if(m==Model::MarkVKnob||m==Model::MarkVSelector)return markFive::tilt;
        if(m==Model::VhDial)return vh4::tilt;
        if(m==Model::JcDial)return jc120::tilt;
        if(m==Model::Bar)return .196f;
        if(m==Model::Paddle||m==Model::Spear)return .038f;
        if(m==Model::Band||m==Model::Inner||m==Model::CompactMT||m==Model::CompactDist)return .219f;
        if(m==Model::Crown) return .101f;
        if(m==Model::Skirted) return .162f;
        if(m==Model::Radio) return .143f;
        if(m==Model::DriverCap) return .115f;
        if(m==Model::OctaveBar) return .136f;
        if(m==Model::ShimmerKnob) return .206f;
        if(m==Model::CompactOD) return .274f;
        if(m==Model::CompactGrip||m==Model::CompactLevel) return .219f;
        return m>=Model::Ocean?.103f:.065f;
    }
    if(m==Model::V3Toggle)return .081f;
    if(hiLever(m))return .061f;
    if(m==Model::V3Slide)return .153f;
    if (m==Model::Mains || m==Model::Din5) return .092f;
    if (m==Model::Foot) return .167f;
    if (m==Model::DriverFoot) return .186f;
    if (octavePlunger(m)) return .201f;
    if (shimmerPlunger(m)) return .151f;
    if (m==Model::OctaveVoice) return .139f;
    if (m==Model::MarkFader) return .113f;
    if (markLever(m)) return .10f;
    if (m==Model::PvKey) return .243f;
    if (m==Model::KeyMode) return .235f;
    if (m>=Model::KeyMetal) return .178f;
    if (m==Model::Vintage||m>=Model::Lever) return 0;
    return m==Model::Precision||m==Model::Honey?.104f:.082f;
}
inline float pivotHeight(Model m) {
    // Scale is engraved on the skirt, not on the centre cap.
    if(m==Model::Crown) return 143.f;
    if(m==Model::PowerSpear) return 31.f;
    if(m==Model::TcKnob)return 21.3f;
    if(m==Model::CaliforniaKnob)return 53.8f;
    if(ts9::dial(m))return 15.97f*ts9::scale(m);
    if(m==Model::MarkVKnob||m==Model::MarkVSelector)return 31.f;
    if(m==Model::VhDial) return vh4::pivot;
    if(m==Model::JcDial) return jc120::pivot;
    if(m==Model::Skirted) return 14.f;
    if(m==Model::CompactGrip||m==Model::CompactOD) return 120.f;
    if(m==Model::CompactLevel) return 154.f;
    if(m==Model::CompactMT||m==Model::CompactDist) return 160.f;
    if(m==Model::Band) return 141.f;
    if(m==Model::DriverCap) return 156.f;
    if(m==Model::DriverFoot) return 12.f;
    if(m==Model::OctaveBar) return 116.f;
    if(m==Model::ShimmerKnob) return 113.f;
    if(octavePlunger(m)) return 11.f;
    if(shimmerPlunger(m)) return 32.f;
    if(m==Model::OctaveVoice) return 31.f;
    if(m==Model::Inner) return 115.f;
    if(m==Model::MarkFader) return 80.f;
    if(markLever(m)||m==Model::V3Toggle) return 35.f;
    if(hiLever(m))return 26.f;
    if(m==Model::V3Slide)return 65.f;
    if (m>=Model::Crown && m<Model::Lever) {
        if(m==Model::Rail)return 23.f;
        if(m==Model::Bar)return 109.f;
        if(m==Model::Paddle||m==Model::Spear) return 75.f;
        return tooling(m).height+3;
    }
    if (m==Model::Mains || m==Model::Din5) return 16.f;
    if (m>=Model::KeyMetal) return 7.f;
    return m==Model::Foot?8.f:(m==Model::Honey?112.f:99.f);
}
class Capture {
    Model model;
    V stock;
    int side, aa, samples;
    float lean, anchor;
    Ground ground;
    std::vector<Surface> hits;
public:
    Capture(Model m,int dim,int supersampling,int ao,float spread,V materialOffset)
        :model(m),stock(materialOffset),side(dim),aa(supersampling),samples(ao),
        lean(profileTilt(m)),anchor(pivotHeight(m)),
        ground(std::min(dim,320),spread),hits(size_t(dim)*dim*aa*aa){}
    bool angled() const { return lean!=0; }
    void prepare(const Scene& scene,int rays,float degrees=0,float pose=0){
        if(model==Model::V3Socket)stock=V{pose*175.63f,-pose*287.74f,0};
        if(model==Model::PowerAmber)stock.z=powerball::tilt(pose);
        // Only the area under the key is sealed, including at the bottom of the stroke.
        if(rays) ground.sample(scene,rays,markLever(model) || model==Model::V3Toggle || hiLever(model) || model==Model::OctaveVoice,
                               model==Model::Rail?49.f:model==Model::KeyMode?40.f:61.f);
        if(!rays&&!angled())return;
        const int w=side;
        // The pedal camera looks a few degrees along the panel. Keep its axis at
        // the inlay. The nearer side of the fluted wall and its cast shadow remain visible.
        V slope=Orientation(-degrees)({ts9::offset(model),lean,0});
        V view=(up-slope).normalized();
        #pragma omp parallel for schedule(dynamic,2)
        for(int y=0;y<w;y++)for(int x=0;x<w;x++){
            for(int j=0;j<aa;j++)for(int i=0;i<aa;i++){
                const int idx=((y*w+x)*aa+j)*aa+i;
                // Rotated 2x2 grid avoids axis-aligned stair stepping on the inlay.
                float dx=aa==2?(.5f+(i?1:-1)*.25f+(j?1:-1)*.125f):(i+.5f)/aa;
                float dy=aa==2?(.5f+(j?1:-1)*.25f-(i?1:-1)*.125f):(j+.5f)/aa;
                V p{((x+dx)/w-.5f)*span,(.5f-(y+dy)/w)*span,512};
                p=p-slope*(p.z-anchor);
                Hit hit=scene.shoot({p,-view});
                auto& s=hits[idx];
                s={};
                if(!hit.tri)continue;
                p=p-view*hit.distance;
                bake(s,scene,hit,model,p,view,samples,hash(idx),stock);
            }
        }
    }
    std::vector<Pixel> render(float degrees) const {
        Orientation angle(degrees);
        V delta=Orientation(-degrees)({ts9::offset(model)*anchor/span,lean*anchor/span,0});
        auto opacity=ground.forAngle(angle,model);
        const int w=side;
        const int area=w*w;
        std::vector<Pixel> frame(4*area);
        #pragma omp parallel for schedule(dynamic,8)
        for(int y=0;y<w;y++)for(int x=0;x<w;x++) {
            V color{},light{},ink{};
            int cell=y*w+x,n=aa*aa,k=0;
            float painted=0;
            for(int j=0;j<n;j++){
                const auto& s=hits[cell*n+j];
                if(s.position.z==0)continue;
                auto pass=shade(s,angle);
                color+=pass.body;
                light+=pass.highlight;
                if(s.inlay){ink+=pass.index*s.inkVisibility;painted+=s.inkVisibility;}
                k++;
            }
            float coverage=float(k)/n;
            float shadow=ground.lookup(opacity,(x+.5f)/w+delta.x,(y+.5f)/w-delta.y);
            // The level knob is tall relative to its diameter. Projection
            // translates the shadow past the atlas cell at a few azimuths.
            // Make the last soft tail vanish inside the *rotated* bounds.
            if(ts9::dial(model) || model==Model::CaliforniaKnob || model==Model::TcKnob || model==Model::MarkVKnob || model==Model::MarkVSelector || model==Model::Bar || model==Model::CompactGrip || model==Model::CompactLevel || model==Model::CompactOD ||
               model==Model::Band || model==Model::Inner || model==Model::CompactMT || model==Model::CompactDist ||
               model==Model::DriverCap || model==Model::ShimmerKnob || model==Model::Crown || model==Model::OctaveBar || model==Model::OctaveVoice || octavePlunger(model) || shimmerPlunger(model)) {
                const float d=std::hypot((x+.5f)/w-.5f,(y+.5f)/w-.5f);
                shadow*=ramp(.485f,.391f,d);
            }
            frame[cell]=layer({.026f,.014f,.009f},shadow);
            if(!k) continue;
            V body=gammaCorrect(color/float(k));
            frame[area+cell]=layer(body,coverage);
            if(painted>0)frame[2*area+cell]=layer(gammaCorrect(ink/painted),painted/k);
            V full=gammaCorrect((color+light)/float(k));
            frame[3*area+cell]=layer({screenChannel(body.x,full.x),screenChannel(body.y,full.y),
                                       screenChannel(body.z,full.z)});
        }
        return frame;
    }
};
} // namespace studio

int main(int argc,char **argv) {
    using namespace studio;
    if(argc<8){
        std::cerr<<"usage: render model output.rgba cell-side count antialias occlusion shadow [poses ...]"<<std::endl;
        return 2;
    }
    using clock=std::chrono::steady_clock;
    const auto t0=clock::now();
    auto elapsed=[&]{return std::chrono::duration<float>(clock::now()-t0).count();};
    try {
        // The four G12T-75s share their turning and the studio light.
        // Each basket has its own sheet of cone stock, cloth and adhesive.
        const std::string part=argv[1];
        const V stock=part=="green12-ne"? V{-93.25f,141.65f,0} :
                      part=="green12-sw"? V{-125.4f,29.8f,0} :
                      part=="green12-se"? V{147.6f,76.4f,0} :
                      part=="green12-nw"? V{36.9f,-37.16f,0} :
                      part=="ceramic12-ne"? V{73.63f,-154.62f,0} :
                      part=="ceramic12-sw"? V{-93.47f,39.59f,0} :
                      part=="ceramic12-se"? V{48.77f,137.18f,0} : V{0,0,0};
        Model model=part.rfind("ceramic12-",0)==0 && stock.x ? Model::Ceramic12 : modelByName(part);
        const int side=std::stoi(argv[3]),count=std::stoi(argv[4]),aa=std::stoi(argv[5]);
        int samples=std::stoi(argv[6]),shadow=std::stoi(argv[7]);
        if(side<64||side>2048||count<1||aa<1||aa>5||samples<1||shadow<1)throw std::invalid_argument("invalid sampling");
        if(argc>8 && argc!=8+count) throw std::invalid_argument("expected one angle per frame");
        omp_set_num_threads(std::clamp(omp_get_max_threads()-4,1,20));
        std::ofstream out(argv[2],std::ios::binary);
        out.exceptions(std::ios::badbit|std::ios::failbit);
        std::cout<<std::fixed<<std::setprecision(2)<<argv[1]<<" | "<<count<<" x "<<side<<"px | "<<aa*aa<<" spp"<<std::endl;
        const bool rotary=model<Model::Lever;
        const float spread=model==Model::Bar?.527f:model==Model::PvKey?.47f:model==Model::Rail?.518f:model==Model::Crown?.443f:model==Model::ShimmerKnob?.456f:shimmerPlunger(model)?.628f:
            ts9::dial(model)?.443f:model==Model::CaliforniaKnob?.541f:model==Model::TcKnob?.493f:model==Model::MarkVKnob?.498f:model==Model::MarkVSelector?.525f:
            model==Model::PowerSpear?.56f:model==Model::VhDial?.463f:model==Model::JcDial?.541f:
            rotary?(model==Model::Vintage?.91f:.81f):.68f;
        Capture capture(model,side,aa,samples,spread,stock);
        Scene fixed;
        if(rotary)makeModel(fixed,model);
        for(int i=0;i<count;i++){
            float u=count<2?.5f:float(i)/(count-1);
            float pose=argc>8?std::stof(argv[8+i]):(rotary?mix(start,stop,u):u);
            auto triangles=fixed.faces();
            if(!rotary) {
                Scene scene;
                makeModel(scene,model,pose);
                triangles=scene.faces();
                capture.prepare(scene,shadow,0,pose);
            } else capture.prepare(fixed,i==0?shadow:0,pose);
            if(!i)std::cout<<triangles<<" triangles | light bake "<<elapsed()<<"s"<<std::endl;
            auto pixels=capture.render(rotary?pose:0.f);
            out.write(reinterpret_cast<char*>(pixels.data()),pixels.size()*sizeof(Pixel));
        }
        out.close();
        std::cout<<"Complete in "<<elapsed()<<"s"<<std::endl;
    } catch(const std::exception& e){ std::cerr<<e.what()<<std::endl;return 1; }
}

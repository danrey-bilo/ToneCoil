// Orthographic product renderer. Model coordinates are right, up and out of the panel.
// The camera looks down the potentiometer axis. One control spans 256 model units.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

namespace studio {
constexpr float tau = 6.28318530718f;
constexpr float rad = tau / 360.f;
constexpr float farPlane = 10000.f;
inline float sq(float x) { return x * x; }
inline float saturate(float t) { return std::clamp(t, 0.f, 1.f); }
inline float smooth(float t) { t = saturate(t); return t * t * (3.f - 2.f * t); }
inline float ramp(float a, float b, float t) { return smooth((t - a) / (b - a)); }
inline float lobef(float t) { return std::exp(-t * t); }
inline float power5(float t) { return sq(sq(t)) * t; }
inline float mix(float a, float b, float t) { return a + t * (b - a); }

struct V {
    float x = 0, y = 0, z = 0;
    float operator[](int i) const { return i == 0 ? x : (i == 1 ? y : z); }
    V operator-() const { return {-x, -y, -z}; }
    V operator+(V b) const { return {x + b.x, y + b.y, z + b.z}; }
    V operator-(V b) const { return {x - b.x, y - b.y, z - b.z}; }
    V operator*(float s) const { return {x * s, y * s, z * s}; }
    V operator*(V b) const { return {x * b.x, y * b.y, z * b.z}; }
    V operator/(float s) const { return *this * (1.f / s); }
    V& operator+=(V b) { return *this = *this + b; }
    float dot(V b) const { return x * b.x + y * b.y + z * b.z; }
    V cross(V b) const { return {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x}; }
    float length() const { return std::sqrt(dot(*this)); }
    V normalized() const { return *this / std::max(1e-10f, length()); }
    V turn(float c, float s) const { return {x*c + y*s, y*c - x*s, z}; }
    V pitch(float a) const { return {x, y*std::cos(a) + z*std::sin(a), z*std::cos(a) - y*std::sin(a)}; }
};
constexpr V up{0, 0, 1}, white{1,1,1};
inline V mix(V a, V b, float t) { return a + (b - a) * t; }
inline V reflect(V view, V n) { return n * (2 * view.dot(n)) - view; }
inline V lo(V a,V b) { return {std::min(a.x,b.x),std::min(a.y,b.y),std::min(a.z,b.z)}; }
inline V hi(V a,V b) { return {std::max(a.x,b.x),std::max(a.y,b.y),std::max(a.z,b.z)}; }
inline float radius(V p) { return std::sqrt(p.x*p.x+p.y*p.y); }
inline uint32_t hash(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    return x ^ (x >> 16);
}
inline float random(uint32_t seed) { return float(hash(seed) >> 8) * (1.f/16777216.f); }
inline float grain(int x, int y) { return random(uint32_t(x) * 0x9e3779b9u ^ uint32_t(y)*0xdb4f0b91u) * 2 - 1; }
inline float noise(float x, float y) {
    int i=int(floorf(x)), j=int(floorf(y));
    float a=smooth(x-i), b=smooth(y-j);
    return mix(mix(grain(i,j),grain(i+1,j),a),mix(grain(i,j+1),grain(i+1,j+1),a),b);
}

enum class Material : uint8_t {
    Panel, Bakelite, Wing, Fluted, Rubber, Amber, Silver, Brass, Gunmetal, Ivory,
    Polished, Nickel, Steel, Carbon, Sleeve, Slot, Chrome, Ring, Gasket,
    Frame, Felt, Surround, Paper, DustCap, Enamel, Copper, Pearl, Slate, Mould, Ruby
};
struct Vertex { V p, n; };
struct Triangle {
    V a,b,c;  // origin, two edge vectors
    V normals[3];
    Material material;
};
struct Ray {
    V p, d, inv;
    Ray(V p, V d):p(p),d(d) {
        const auto inverse=[](float x){ return std::abs(x)<1e-9f ? 1e10f : 1.f/x; };
        inv={inverse(d.x),inverse(d.y),inverse(d.z)};
    }
};
struct Hit {
    const Triangle *tri = nullptr;
    float distance = farPlane, u = 0, v = 0;
    V normal() const {
        const auto &n=tri->normals;
        return (n[0]*(1-u-v)+n[1]*u+n[2]*v).normalized();
    }
};
struct Box {
    V a{farPlane,farPlane,farPlane}, b{-farPlane,-farPlane,-farPlane};
    void include(V p) { a=lo(a,p); b=hi(b,p); }
    bool intersects(const Ray& r, float maxDistance) const {
        V u=(a-r.p)*r.inv, v=(b-r.p)*r.inv, l=lo(u,v), h=hi(u,v);
        return std::max(std::max(l.x,l.y),std::max(l.z,0.f)) <= std::min(std::min(h.x,h.y),std::min(h.z,maxDistance));
    }
};
struct Branch { Box box; int begin=0, end=0, left=0, right=0; };
class Scene {
    std::vector<Triangle> triangles;
    std::vector<Branch> branches;
    static V middle(const Triangle& t) { return t.a+(t.b+t.c)*(1.f/3); }
    int build(int begin,int end) {
        int idx=int(branches.size());
        branches.emplace_back();
        Branch branch;
        Box centres;
        for(int i=begin;i<end;i++) {
            const auto& t=triangles[i];
            centres.include(middle(t));
            branch.box.include(t.a);
            branch.box.include(t.a+t.b);
            branch.box.include(t.a+t.c);
        }
        // Give coincident faces a nonzero thickness for axis-aligned camera rays.
        branch.box.a=branch.box.a-white*.0003f;
        branch.box.b=branch.box.b+white*.0003f;
        if(end-begin<=6) {
            branch.begin=begin;
            branch.end=end;
        } else {
            V dim=centres.b-centres.a;
            int k=dim.x>dim.y?0:1;
            if(dim.z>dim[k]) k=2;
            int mid=(begin+end)/2;
            std::nth_element(triangles.begin()+begin,triangles.begin()+mid,triangles.begin()+end,
                [k](const Triangle& a,const Triangle& b){return middle(a)[k]<middle(b)[k];});
            branch.left=build(begin,mid);
            branch.right=build(mid,end);
        }
        branches[idx]=branch;
        return idx;
    }
public:
    void finish(){ build(0,int(triangles.size())); }
    size_t faces() const { return triangles.size(); }
    void add(Vertex a,Vertex b,Vertex c,Material m) {
        V e=b.p-a.p, f=c.p-a.p;
        if(e.cross(f).dot(e.cross(f))<1e-15f) return;
        triangles.push_back({a.p,e,f,{a.n,b.n,c.n},m});
    }
    template<bool any=false> Hit shoot(const Ray& ray,float range=farPlane) const {
        Hit result;
        result.distance=range;
        int stack[64]={0}, n=1;
        while(n) {
            const auto& node=branches[stack[--n]];
            if(!node.box.intersects(ray,result.distance)) continue;
            if(node.left) {
                stack[n++]=node.left;
                stack[n++]=node.right;
                continue;
            }
            for(int i=node.begin;i<node.end;i++) {
                const auto& t=triangles[i];
                V p=ray.d.cross(t.c), s=ray.p-t.a;
                float det=t.b.dot(p);
                if(std::abs(det)<1e-10f) continue;
                float u=s.dot(p)/det;
                if(u<-.00001f || u>1.00001f) continue;
                V q=s.cross(t.b);
                float v=ray.d.dot(q)/det;
                if(v<-.00001f || u+v>1.00001f) continue;
                float d=t.c.dot(q)/det;
                if(d<.003f || d>=result.distance) continue;
                result={&t,d,u,v};
                if constexpr(any) return result;
            }
        }
        return result;
    }
    bool blocked(V p,V d,float range=farPlane) const { return shoot<true>({p,d},range).tri!=nullptr; }
};

// A parametric grid with smooth vertex normals. Both profile and azimuth
// derivatives come from the actual shape, including flutes and rolled edges.
template<class Point, class Type>
void surface(Scene& scene, int rows, int columns, Point point, Type type, float sign=1.f) {
    std::vector<Vertex> mesh(rows*columns);
    auto at=[&](int i,int j)->Vertex&{return mesh[std::clamp(i,0,rows-1)*columns+(j+columns)%columns];};
    for(int i=0;i<rows;i++) for(int j=0;j<columns;j++) at(i,j).p=point(i,j*tau/columns);
    for(int i=0;i<rows;i++) for(int j=0;j<columns;j++) {
        V p=at(i,j).p,du=at(i,j+1).p-at(i,j-1).p;
        if(du.dot(du)<1e-14f) du=at(i?i-1:1,j+1).p-at(i?i-1:1,j-1).p;
        V dv=(at(i+1,j).p-p).normalized()+(p-at(i-1,j).p).normalized();
        at(i,j).n=dv.cross(du).normalized()*sign;
    }
    for(int i=1;i<rows;i++) for(int j=0;j<columns;j++) {
        auto mat=type(i);
        auto a=at(i-1,j), b=at(i-1,j+1), c=at(i,j+1), d=at(i,j);
        scene.add(a,b,c,mat);
        scene.add(a,c,d,mat);
    }
}
} // namespace studio

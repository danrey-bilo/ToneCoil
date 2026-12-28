#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace reyfx {
inline float ts_float(std::uint32_t bits) { float v; std::memcpy(&v,&bits,4); return v; }

struct OverScreamSettings {
    float drive=0.9375f, volume=0.6328125f, tone=1.0f;
    float input_gain=ts_float(0x3f64a1ca), output_gain=1.0f;
    bool oversample=true, bypass=false;
};

// The two state variables occupy rows padded to four floats in the original
// circuit algebra. Keeping the padding also preserves its arithmetic order.
struct TubeScreamerCircuit {
    std::array<float,8> a{}, p{}, k{}, inverse{}, sum{};
    std::array<float,4> b{}, c{}, d{}, e{}, f{}, j{}, q{}, r{};
    std::array<float,4> state{}, previous_input{}, voltage{}, current{};
    struct Point { float x=0,y=0,original_x=0; };
    std::array<Point,1999> table{};

    TubeScreamerCircuit() {
        for (std::size_t i=0;i<table.size();++i) {
            // The table grid is computed in double, then rounded to float.
            const float x=float((double(i)/double(table.size()-1))*2.0 + -1.0);
            table[i]={x,diode(x)-diode(-x),x};
        }
    }
    static float diode(float value) {
        // Located model 0: saturation current 2.55 nA, ideality 1.75,
        // thermal voltage 26 mV. The original's other terms multiply zero.
        const float exponential=std::exp(value/(1.75f*0.026000000536441803f));
        return (exponential-1.0f)*2.5499999889437857e-9f;
    }
    static void invert(std::array<float,8>& matrix) {
        std::array<int,2> pivot{},rows{},columns{};
        for (int step=0;step<2;++step) {
            float biggest=0;int row=-1,column=-1;
            for(int j=0;j<2;++j) if(pivot[j]!=1) {
                for(int n=0;n<2;++n) if(pivot[n]==0) {
                    const float value=std::fabs(matrix[j*4+n]);
                    if(biggest<=value) { biggest=value;row=j;column=n; }
                }
            }
            if(row<0||column<0)throw std::runtime_error("Singular circuit matrix");
            ++pivot[column];
            if(row!=column)for(int n=0;n<2;++n)std::swap(matrix[row*4+n],matrix[column*4+n]);
            rows[step]=row;columns[step]=column;
            const float diagonal=matrix[column*4+column];
            if(diagonal==0)throw std::runtime_error("Zero circuit pivot");
            matrix[column*4+column]=1.0f;
            const float reciprocal=1.0f/diagonal;
            for(int n=0;n<2;++n)matrix[column*4+n]=reciprocal*matrix[column*4+n];
            for(int other=0;other<2;++other)if(other!=column) {
                const float multiplier=matrix[other*4+column];
                matrix[other*4+column]=0;
                for(int n=0;n<2;++n)matrix[other*4+n]=matrix[other*4+n]-multiplier*matrix[column*4+n];
            }
        }
        for(int step=1;step>=0;--step)if(rows[step]!=columns[step])
            for(int n=0;n<2;++n)std::swap(matrix[n*4+rows[step]],matrix[n*4+columns[step]]);
    }
    static float dot4(const float* x,const float* y) {
        return ((x[0]*y[0]+x[2]*y[2])+x[1]*y[1])+x[3]*y[3];
    }
    void design(float drive,float rate,bool oversample) {
        a.fill(0);b.fill(0);c.fill(0);d.fill(0);e.fill(0);f.fill(0);
        const float resistance=(drive*500000.0f+51000.0f)*5.099999936166721e-11f;
        a[0]=ts_float(0xc58d777b);a[4]=ts_float(0xca7ea1a6);a[5]=-1.0f/resistance;
        b[0]=ts_float(0x458d777b);b[1]=ts_float(0x4a7ea1a6);
        c[1]=ts_float(0xd09216fe);d[1]=1.0f;
        const float fs=(oversample?4.0f:1.0f)*rate;
        k.fill(0);k[0]=fs+fs;k[5]=fs+fs;
        for(std::size_t i=0;i<8;++i)inverse[i]=k[i]-a[i];
        invert(inverse);
        j.fill(0);q.fill(0);r.fill(0);p.fill(0);
        for(int i=0;i<2;++i)j[i]=dot4(inverse.data()+4*i,c.data());
        for(std::size_t i=0;i<8;++i)sum[i]=a[i]+k[i];
        for(int i=0;i<2;++i)for(int m=0;m<2;++m)
            for(int n=0;n<4;++n)p[i*4+n]=p[i*4+n]+sum[m*4+n]*inverse[i*4+m];
        for(int i=0;i<2;++i)q[i]=dot4(inverse.data()+4*i,b.data());
        r[0]=dot4(d.data(),j.data());
        for(int i=0;i<4;++i)r[i]=f[i]+r[i];
        for(auto& point:table)point.x=point.original_x-r[0]*point.y;
    }
    void reset() {state.fill(0);previous_input.fill(0);voltage.fill(0);current.fill(0);}
    float nonlinear(float x) const {
        if(table.front().x>=x)return (x-table.front().x)*0.0f+table.front().y;
        if(x>=table.back().x)return (x-table.back().x)*0.0f+table.back().y;
        int low=0,high=int(table.size())-1;
        while(high-low>1) {
            const int mid=(high+low)/2;
            if(table[mid].x<=x)low=mid;else high=mid;
        }
        const float fraction=(x-table[low].x)/(table[high].x-table[low].x);
        return (1.0f-fraction)*table[low].y+fraction*table[high].y;
    }
    float process(float input) {
        const float both=input+previous_input[0];
        float h0=state[1]*p[1]+state[0]*p[0];
        float h1=state[0]*p[4]+state[1]*p[5];
        h0=h0+both*q[0];h1=h1+both*q[1];
        h1=h1+current[0]*j[1];h0=h0+current[0]*j[0];
        float v=h1*d[1]+h0*d[0];v=v+input*e[0];
        current[0]=nonlinear(v);
        state[0]=j[0]*current[0]+h0;state[1]=j[1]*current[0]+h1;
        voltage[0]=current[0]*r[0]+v;previous_input[0]=input;
        return state[1]+previous_input[0];
    }
};

class OverScream {
public:
    void prepare(float rate,std::size_t block) {
        if(!std::isfinite(rate)||rate<32000||rate>192000||block==0||block>(1u<<20))
            throw std::invalid_argument("Unsupported rate or block size");
        rate_=rate;max_block_=block;design_highpass();design_tone();
        circuit_.design(settings_.drive,rate_,settings_.oversample);dirty_=false;reset();
    }
    void set_drive(float value) {unit(value);settings_.drive=value;dirty_=true;}
    void set_volume(float value) {unit(value);settings_.volume=value;}
    void set_tone(float value) {unit(value);settings_.tone=value;if(rate_)design_tone();}
    void set_oversample(bool value) {settings_.oversample=value;dirty_=true;}
    void set_bypass(bool value) {settings_.bypass=value;}
    const OverScreamSettings& settings()const{return settings_;}
    void restore_settings(const OverScreamSettings& value) {
        if(!std::isfinite(value.input_gain)||!std::isfinite(value.output_gain))throw std::invalid_argument("Nonfinite gain");
        set_drive(value.drive);set_volume(value.volume);set_tone(value.tone);set_oversample(value.oversample);
        settings_.input_gain=value.input_gain;settings_.output_gain=value.output_gain;settings_.bypass=value.bypass;
    }
    void reset() {highpass_[3]=0;tone_[5]=0;tone_[6]=0;circuit_.reset();up_.fill(0);down_.fill(0);}
    void process(const float* input,float* output,std::size_t frames) {
        if(!rate_||frames>max_block_)throw std::invalid_argument("Prepare a sufficiently large block first");
        if(settings_.bypass){std::copy(input,input+frames,output);return;}
        if(dirty_) {
            circuit_.design(settings_.drive,rate_,settings_.oversample);
            if(settings_.oversample){up_.fill(0);down_.fill(0);}
            dirty_=false;
        }
        const float gain=settings_.output_gain*settings_.volume;
        for(std::size_t i=0;i<frames;++i) {
            float x=input[i]*settings_.input_gain;
            const float hp=x*highpass_[0]+highpass_[3];
            highpass_[3]=x*highpass_[1]-hp*highpass_[2];x=hp;
            if(settings_.oversample) {
                auto points=interpolate(x);
                for(auto& point:points)point=circuit_.process(point);
                x=decimate(points);
            } else x=circuit_.process(x);
            const float y=x*tone_[0]+tone_[5];
            tone_[5]=(x*tone_[1]-y*tone_[3])+tone_[6];
            tone_[6]=x*tone_[2]-y*tone_[4];
            output[i]=gain*y;
        }
    }
    const TubeScreamerCircuit& circuit() const{return circuit_;}
    const std::array<float,5>& highpass()const{return highpass_;}
    const std::array<float,7>& tone_filter()const{return tone_;}
    std::vector<unsigned char> save_state() const {
        std::vector<unsigned char> bytes;
        auto word=[&bytes](std::uint32_t v){for(int i=0;i<4;++i)bytes.push_back(static_cast<unsigned char>(v>>(i*8)));};
        auto real=[&word](float v){std::uint32_t u;std::memcpy(&u,&v,4);word(u);};
        auto array=[&real](const auto& a){for(float v:a)real(v);};
        word(0x31535354);word(1);real(rate_);word(static_cast<unsigned>(max_block_));
        word((settings_.oversample?1u:0u)|(settings_.bypass?2u:0u)|(dirty_?4u:0u));
        real(settings_.drive);real(settings_.volume);real(settings_.tone);real(settings_.input_gain);real(settings_.output_gain);
        array(highpass_);array(tone_);array(up_);array(down_);
        const auto& c=circuit_;
        array(c.a);array(c.b);array(c.c);array(c.d);array(c.e);array(c.f);array(c.j);array(c.q);array(c.r);
        array(c.p);array(c.k);array(c.inverse);array(c.sum);array(c.state);array(c.previous_input);array(c.voltage);array(c.current);
        for(const auto& point:c.table){real(point.x);real(point.y);real(point.original_x);}
        return bytes;
    }
    void restore_state(const unsigned char* data,std::size_t size) {
        std::size_t pos=0;
        auto word=[&](){if(size-pos<4)throw std::invalid_argument("Truncated TSS1 state");std::uint32_t v=0;for(int i=0;i<4;++i)v|=std::uint32_t(data[pos++])<<(i*8);return v;};
        auto real=[&](){const auto u=word();float v;std::memcpy(&v,&u,4);if(!std::isfinite(v))throw std::invalid_argument("Nonfinite TSS1 state");return v;};
        if(word()!=0x31535354||word()!=1)throw std::invalid_argument("Unsupported TSS1 state");
        OverScream restored;
        restored.rate_=real();restored.max_block_=word();const auto flags=word();
        if(restored.rate_<32000||restored.rate_>192000||!restored.max_block_||restored.max_block_>(1u<<20)||flags>7)
            throw std::invalid_argument("Invalid TSS1 preparation");
        restored.settings_.oversample=(flags&1)!=0;restored.settings_.bypass=(flags&2)!=0;restored.dirty_=(flags&4)!=0;
        restored.settings_.drive=real();restored.settings_.volume=real();restored.settings_.tone=real();
        unit(restored.settings_.drive);unit(restored.settings_.volume);unit(restored.settings_.tone);
        restored.settings_.input_gain=real();restored.settings_.output_gain=real();
        auto array=[&real](auto& a){for(float& v:a)v=real();};
        array(restored.highpass_);array(restored.tone_);array(restored.up_);array(restored.down_);
        auto& c=restored.circuit_;
        array(c.a);array(c.b);array(c.c);array(c.d);array(c.e);array(c.f);array(c.j);array(c.q);array(c.r);
        array(c.p);array(c.k);array(c.inverse);array(c.sum);array(c.state);array(c.previous_input);array(c.voltage);array(c.current);
        for(auto& point:c.table){point.x=real();point.y=real();point.original_x=real();}
        if(pos!=size)throw std::invalid_argument("Unexpected TSS1 state length");
        *this=std::move(restored);
    }
private:
    static void unit(float v){if(!std::isfinite(v)||v<0||v>1)throw std::invalid_argument("Control must be in [0,1]");}
    void design_highpass() {
        const float twice=rate_+rate_;
        const float reciprocal=1.0f/(twice+99.965476989746094f);
        highpass_[0]=twice*reciprocal;highpass_[1]=(0.0f-twice)*reciprocal;
        highpass_[2]=(99.965476989746094f-twice)*reciprocal;
    }
    void design_tone() {
        const float t=1.0f-settings_.tone, a=t*4.4000000953674316f,b=t*44.0f,c=t*2.200000047683716f;
        const float den2=(t*0.0096800010651350021f-(t*0.0096800010651350021f)*t)+0.00010648000944685191f;
        const float den1=(((((2.7323999404907227f-a*t)-b*t)+c)+a)+b);
        const float num1=((2.6840000152587891f-b*t)-c)+b;
        const float fs=rate_+rate_,dn2=(fs*fs)*den2,nn2=(fs*fs)*0.0f;
        const float reciprocal=1.0f/((fs*den1+11000.0f)+dn2);
        tone_[1]=((10000.0f-nn2)+(10000.0f-nn2))*reciprocal;
        tone_[0]=((fs*num1+10000.0f)+nn2)*reciprocal;
        tone_[2]=((10000.0f-fs*num1)+nn2)*reciprocal;
        tone_[4]=((11000.0f-fs*den1)+dn2)*reciprocal;
        tone_[3]=((11000.0f-dn2)+(11000.0f-dn2))*reciprocal;
    }
    std::array<float,4> interpolate(float x) {
        constexpr float a=0.19284254312515259f,b=0.67263507843017578f;
        const float p=(x-up_[4])*a+up_[0],q=(x-up_[5])*b+up_[1];
        const float r=(p-up_[6])*a+up_[2],s=(p-up_[7])*b+up_[3];
        const float t=(q-r)*a+p,u=(q-s)*b+p;
        up_={x,x,q,q,p,q,t,u};return {r,s,t,u};
    }
    float decimate(const std::array<float,4>& x) {
        constexpr float a=0.19284254312515259f,b=0.67263507843017578f;
        const float p=(x[0]-down_[6])*a+down_[2],q=(x[1]-down_[7])*b+down_[3];
        const float r=(x[2]-p)*a+x[0],s=(x[3]-q)*b+x[1];
        const float t=(p+down_[7])*0.5f,u=(r+q)*0.5f;
        const float v=(t-down_[4])*a+down_[0];
        const float result=(v+down_[5])*0.5f;
        const float w=(u-down_[5])*b+down_[1];
        down_={t,u,x[2],x[3],v,w,r,s};return result;
    }
    OverScreamSettings settings_;
    float rate_=0;std::size_t max_block_=0;bool dirty_=false;
    TubeScreamerCircuit circuit_;
    std::array<float,5> highpass_{};
    std::array<float,7> tone_{};
    std::array<float,8> up_{},down_{};
};
}

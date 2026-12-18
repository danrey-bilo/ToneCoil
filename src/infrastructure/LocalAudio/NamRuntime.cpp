#include "NamRuntime.h"
#include "NamModel.h"
#include "FileRateRender.h"
#include <NAM/dsp.h>
#include <algorithm>

namespace tonecoil::localAudio {
namespace {
class NamRender final : public LocalRender {
public:
    NamRender(const NamModel& model,int block,int channels) : rate(model.sampleRate)
    {
        chunk = std::min(512, block);
        bytes = (model.weights.size() * channels + chunk) * sizeof(float);
        scratch.resize(chunk);
        for (int i=0; i<channels; ++i) {
            auto dsp=model.definition->create(model.weights, rate);
            dsp->Reset(rate,chunk);
            instances.push_back(std::move(dsp));
        }
    }
    void process(float* const* data,int count,int frames) override
    {
        for(int c=0;c<count;++c)
            for(int start=0;start<frames;start+=chunk) {
                const int n=std::min(chunk,frames-start);
                float* input=data[c]+start;
                float* output=scratch.data();
                instances[c]->process(&input,&output,n);
                std::copy_n(output,n,input);
            }
    }
    void describe(SlotOptions& options) const override { options.sourceSampleRate = rate; }
    std::uint64_t estimatedBytes() const noexcept override { return bytes; }
private:
    std::uint64_t bytes = 0;
    double rate;
    std::vector<std::unique_ptr<nam::DSP>> instances;
    std::vector<float> scratch;
    int chunk=0;
};
}
void validateNam(std::span<const unsigned char> bytes) { (void)readNamModel(bytes); }
std::unique_ptr<LocalRender> prepareNam(std::span<const unsigned char> bytes,double rate,int block,int channels)
{
    auto model = readNamModel(bytes);
    return atFileRate(rate, model.sampleRate, block, channels, [&](int nativeBlock) {
        return std::make_unique<NamRender>(model, nativeBlock, channels);
    });
}
}

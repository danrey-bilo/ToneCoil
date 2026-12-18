#pragma once

namespace reyfx {

// Keep the native 2:1 spring decimator and interpolator in phase when a callback
// ends halfway through a pair. Only even frames enter the IR. The odd frame still
// advances both filter cascades, so no dry-path delay or lookahead is necessary.
struct SpringPhase {
    bool odd{};

    static float filter(float* stage, float input) {
        for (unsigned i = 0; i < 4; ++i, stage += 7) {
            const float output = input * stage[0] + stage[5];
            stage[5] = (input * stage[1] - output * stage[3]) + stage[6];
            stage[6] = input * stage[2] - output * stage[4];
            input = output;
        }
        return input;
    }

    template<class IR>
    void render(IR& ir, float* down, float* up, float* send, float* wet,
                const float* input, float* output, unsigned frames) {
        unsigned count = 0;
        for (unsigned i = 0; i < frames; ++i) {
            const float sample = filter(down, input[i]);
            if ((i & 1u) == odd) send[count++] = sample;
        }
        if (count) ir.process(send, wet, count);
        unsigned position = 0;
        for (unsigned i = 0; i < frames; ++i) {
            const float sample = (i & 1u) == odd ? 2.0f * wet[position++] : 0.0f;
            output[i] = 2.0f * filter(up, sample);
        }
        odd ^= (frames & 1u) != 0;
    }
};

}

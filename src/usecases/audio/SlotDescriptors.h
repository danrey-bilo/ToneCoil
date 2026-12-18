#pragma once

#include "core/audio/ChannelConverter.h"
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace tonecoil {
using ChoiceValues = std::map<std::string, std::uint32_t>;
using ControlValues = std::map<std::string, double>;

// Older sessions can mark a split as a warm-up boundary.
inline bool validConverterChoices(std::string_view id, const ChoiceValues& values) {
    return values.empty() || (id == converter::splitId && values.size() == 1
        && values.begin()->first == converter::warmup && values.begin()->second == 1);
}

struct ChoiceSpec {
    std::string id, name;
    std::shared_ptr<const std::vector<std::string>> items;
    std::uint32_t defaultIndex = 0;
};
struct SlotOptions {
    int number = 0;
    std::string effectId;
    std::vector<ChoiceSpec> choices;
    struct Control {
        std::string id, name, unit;
        double minimum, maximum, step, value;
        bool live = false;
    };
    std::vector<Control> controls;
    bool bypassed = false;
    double sourceSampleRate = 0.;
    std::string assetRevision;
};
enum class ChannelFeed { module, through, left, right, sum };
enum class ChannelProcessing { full, mono, left, right, direct };

} // namespace tonecoil

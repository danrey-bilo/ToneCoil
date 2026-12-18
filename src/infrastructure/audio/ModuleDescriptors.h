#pragma once

#include "core/audio/ParameterLimits.h"
#include "usecases/audio/SlotDescriptors.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace tonecoil::engineDetail {
inline constexpr uint32_t maxDomainFrames = 4096;
inline constexpr int maxLatencySamples = 262144;
inline constexpr double maxTailSeconds = 86400.;

inline bool validControl(const SlotOptions::Control& spec, const std::vector<SlotOptions::Control>& controls) {
    return limits::validKey(spec.id) && !spec.name.empty()
        && spec.name.size() <= limits::labelBytes && spec.unit.size() <= limits::labelBytes
        && std::isfinite(spec.minimum) && std::isfinite(spec.maximum) && spec.minimum < spec.maximum
        && std::isfinite(spec.step) && spec.step >= 0.
        && spec.value >= spec.minimum && spec.value <= spec.maximum
        && std::ranges::none_of(controls, [&](const auto& seen) { return seen.id == spec.id; });
}

// Several WebAssembly descriptors can point to the same item list.
// Charge a shared list once against the per-instance catalog budget.
template <typename Table>
class ChoiceCatalog {
public:
    explicit ChoiceCatalog(std::vector<ChoiceSpec>& output) : choices(output) {}

    template <typename Label>
    const char* append(std::string_view key, std::string_view name, uint32_t count, uint32_t defaultIndex,
                       Table table, Label readLabel) {
        if (!limits::validKey(key) || name.empty() || name.size() > limits::labelBytes ||
            count > limits::choiceItems || defaultIndex >= count)
            return "Invalid choice descriptor";
        if (std::ranges::any_of(choices, [&](const auto& seen) { return seen.id == key; }))
            return "Invalid or duplicate choice ID";

        auto& list = lists[table];
        if (!list || list->size() != count) {
            const auto overhead = sizeof(std::string) * count;
            if (overhead > remainingBytes) return "Choice catalog too large";
            remainingBytes -= overhead;
            auto items = std::make_shared<std::vector<std::string>>();
            items->reserve(count);
            for (uint32_t i = 0; i < count; ++i) {
                auto label = readLabel(i);
                if (label.empty() || label.size() > limits::labelBytes || label.size() + 1 > remainingBytes)
                    return "Invalid or oversized choice catalog";
                remainingBytes -= label.size() + 1;
                items->emplace_back(std::move(label));
            }
            list = std::move(items);
        }
        choices.push_back({std::string(key), std::string(name), list, defaultIndex});
        return nullptr;
    }

private:
    std::vector<ChoiceSpec>& choices;
    std::map<Table, std::shared_ptr<const std::vector<std::string>>> lists;
    std::size_t remainingBytes = limits::catalogBytes;
};
}

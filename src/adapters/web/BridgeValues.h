#pragma once

#include <juce_core/juce_core.h>
#include <initializer_list>
#include <memory>
#include <utility>

namespace tonecoil::web
{
using juce::Identifier;
using juce::DynamicObject;
using juce::var;
using Fields = std::initializer_list<std::pair<Identifier, var>>;
inline var object(Fields fields)
{
    auto result = std::make_unique<DynamicObject>();
    for (const auto& [key, value] : fields) result->setProperty(key, value);
    return var(result.release());
}
}

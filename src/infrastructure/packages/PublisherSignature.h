#pragma once

#include "vendor/monocypher/monocypher-ed25519.h"
#include <juce_core/juce_core.h>

namespace tonecoil::publisher
{
inline bool verifies(const juce::String& key, const juce::MemoryBlock& message,
                     const juce::MemoryBlock& signature)
{
    if (key.length() != 64 || !key.containsOnly("0123456789abcdefABCDEF") || signature.getSize() != 64)
        return false;
    juce::MemoryBlock publicKey;
    publicKey.loadFromHexString(key);
    return publicKey.getSize() == 32
        && crypto_ed25519_check(static_cast<const uint8_t*>(signature.getData()),
                               static_cast<const uint8_t*>(publicKey.getData()),
                               static_cast<const uint8_t*>(message.getData()), message.getSize()) == 0;
}
}

#pragma once

#include "usecases/session/SessionState.h"

namespace tonecoil::patch
{
struct EditCandidate
{
    Chain chain;
    std::uint64_t lastInstance;
    std::uint64_t selected = 0;
    bool changed = false;
};

// Edits a session copy. The caller publishes it only after successful validation.
juce::Result applyEdit(EditCandidate&, const Edit&, std::optional<ChainSlot> insertion);
}

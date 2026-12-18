#include "PanelState.h"
#include "usecases/session/SignalFlow.h"
#include <algorithm>

namespace tonecoil
{
signal::RoutingView PanelState::routing() const
{
    return {.chain = chain,
            .options = options,
            .inputChannels = inputChannels,
            .outputChannels = outputChannels,
            .explicitRouting = explicitRouting,
            .libraryReady = libraryReady,
            .audioGraphReady = audioGraphReady,
            .isInstalled = [this](const juce::String& id) {
                return std::ranges::find(library, id, &InstalledEffect::id) != library.end();
            }};
}
}

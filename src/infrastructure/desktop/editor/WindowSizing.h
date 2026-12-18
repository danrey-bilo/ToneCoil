#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace tonecoil
{
// JUCE uses logical coordinates. The Full HD ceiling is expressed in physical pixels.
struct WindowSizing
{
    struct Axis { int minimum, initial, maximum; };
    Axis width, height;

    static WindowSizing forDisplay(const juce::Displays::Display& display)
    {
        const auto screen = display.logicalBounds.getLargestIntegerWithin();
        const auto work = display.userBounds.getLargestIntegerWithin();
        const auto axis = [scale = display.scale](int length, int available, int minimum, int cap) {
            const int maximum = juce::jmax(1, juce::jmin(available, static_cast<int>(cap / scale)));
            minimum = juce::jmin(minimum, maximum);
            return Axis{minimum, juce::jlimit(minimum, maximum, juce::roundToInt(length * 0.6)), maximum};
        };
        return {axis(screen.getWidth(), work.getWidth(), 760, 1920),
                axis(screen.getHeight(), work.getHeight(), 440, 1080)};
    }
};
}

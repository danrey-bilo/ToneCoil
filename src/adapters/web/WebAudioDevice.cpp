#include "WebAudioDevice.h"

namespace tonecoil
{
using namespace juce;

bool hasActiveOutput(AudioDeviceManager& manager)
{
    auto* device = manager.getCurrentAudioDevice();
    return device && device->isOpen() && device->isPlaying() && !device->getActiveOutputChannels().isZero();
}

var deviceSettings(AudioDeviceManager& manager)
{
    auto result = std::make_unique<DynamicObject>();
    StringArray types;
    for (auto* type : manager.getAvailableDeviceTypes()) types.add(type->getTypeName());
    result->setProperty("types", types);
    result->setProperty("type", manager.getCurrentAudioDeviceType());
    if (auto* type = manager.getCurrentDeviceTypeObject()) {
        type->scanForDevices();
        result->setProperty("inputs", type->getDeviceNames(true));
        result->setProperty("outputs", type->getDeviceNames(false));
        result->setProperty("separate", type->hasSeparateInputsAndOutputs());
    }
    const auto setup = manager.getAudioDeviceSetup();
    result->setProperty("input", setup.inputDeviceName);
    result->setProperty("output", setup.outputDeviceName);
    result->setProperty("outputReady", hasActiveOutput(manager));
    if (auto* device = manager.getCurrentAudioDevice()) {
        Array<var> rates, buffers;
        for (auto rate : device->getAvailableSampleRates()) rates.add(rate);
        for (auto size : device->getAvailableBufferSizes()) buffers.add(size);
        result->setProperty("rates", rates);
        result->setProperty("buffers", buffers);
        result->setProperty("rate", device->getCurrentSampleRate());
        result->setProperty("buffer", device->getCurrentBufferSizeSamples());
        result->setProperty("panel", device->hasControlPanel());
        const auto channels = [](const StringArray& names, const BigInteger& active) {
            Array<var> list;
            for (int i = 0; i < names.size(); ++i) {
                auto channel = std::make_unique<DynamicObject>();
                channel->setProperty("name", names[i]);
                channel->setProperty("active", active[i]);
                list.add(var(channel.release()));
            }
            return list;
        };
        result->setProperty("inPorts", channels(device->getInputChannelNames(), device->getActiveInputChannels()));
        result->setProperty("outPorts", channels(device->getOutputChannelNames(), device->getActiveOutputChannels()));
    }
    return var(result.release());
}

String editDevice(AudioDeviceManager& manager, const String& key, const var& value)
{
    if (key == "test") {
        if (!hasActiveOutput(manager)) return "audio.noActiveOutput";
        manager.playTestSound();
        return {};
    }
    if (key == "type") {
        for (auto* type : manager.getAvailableDeviceTypes())
            if (type->getTypeName() == value.toString()) manager.setCurrentAudioDeviceType(type->getTypeName(), true);
        return {};
    }
    auto setup = manager.getAudioDeviceSetup();
    auto* type = manager.getCurrentDeviceTypeObject();
    auto* device = manager.getCurrentAudioDevice();
    if (key == "input" || key == "output") {
        if (!type || !(value.toString().isEmpty() || type->getDeviceNames(key == "input").contains(value.toString()))) return {};
        if (key == "input" || !type->hasSeparateInputsAndOutputs()) setup.inputDeviceName = value.toString();
        if (key == "output" || !type->hasSeparateInputsAndOutputs()) setup.outputDeviceName = value.toString();
        setup.useDefaultInputChannels = setup.useDefaultOutputChannels = true;
    } else if (!device) return {};
    else if (key == "panel") { device->showControlPanel(); return {}; }
    else if (key == "rate" && device->getAvailableSampleRates().contains((double)value)) setup.sampleRate = (double)value;
    else if (key == "buffer" && device->getAvailableBufferSizes().contains((int)value)) setup.bufferSize = (int)value;
    else if (key == "inPorts" || key == "outPorts") {
        const bool input = key == "inPorts";
        const int index = (int)value;
        auto& mask = input ? setup.inputChannels : setup.outputChannels;
        mask = input ? device->getActiveInputChannels() : device->getActiveOutputChannels();
        if (!isPositiveAndBelow(index, input ? device->getInputChannelNames().size() : device->getOutputChannelNames().size())) return {};
        if (input) {
            mask.clear();
            mask.setBit(index);
        } else {
            if (mask[index] && mask.countNumberOfSetBits() == 1) return {};
            if (!mask[index] && mask.countNumberOfSetBits() >= 2) mask.clearBit(mask.findNextSetBit(0));
            mask.setBit(index, !mask[index]);
        }
        (input ? setup.useDefaultInputChannels : setup.useDefaultOutputChannels) = false;
    } else return {};
    return manager.setAudioDeviceSetup(setup, true);
}
}

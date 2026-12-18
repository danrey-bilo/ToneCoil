#pragma once

#include <cstdint>

struct tonecoil_choice_spec_v1 {
    const char* id;
    const char* name;
    uint32_t item_count;
    uint32_t default_index;
    const char* const* items;
};

struct tonecoil_control_spec_v1 {
    const char* id;
    const char* name;
    const char* unit;
    double minimum;
    double maximum;
    double step;
    double default_value;
};

#ifndef TONECOIL_EFFECT_H
#define TONECOIL_EFFECT_H

#include <stdint.h>

#if defined(_WIN32)
#if defined(TONECOIL_BUILD_EFFECT)
#define TONECOIL_EFFECT_EXPORT __declspec(dllexport)
#else
#define TONECOIL_EFFECT_EXPORT
#endif
#define TONECOIL_EFFECT_CALL __cdecl
#else
#define TONECOIL_EFFECT_EXPORT __attribute__((visibility("default")))
#define TONECOIL_EFFECT_CALL
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define TONECOIL_EFFECT_ABI_V1 1u

typedef struct tonecoil_audio_config_v1 {
    uint32_t struct_size;
    uint32_t channel_count;
    uint32_t max_frames;
    double sample_rate;
} tonecoil_audio_config_v1;

// The module contains its exceptions. setup returns an independent handle or NULL.
// The module owns the handle and frees it in release.
typedef struct tonecoil_effect_api_v1 {
    uint32_t abi_version;
    uint32_t struct_size;
    const char* effect_id;
    void* (TONECOIL_EFFECT_CALL *setup)(const tonecoil_audio_config_v1* config);
    // In-place planar float32, 1..max_frames frames, channel_count from setup.
    // One caller per instance. No allocation, locks, I/O, or retained buffer pointers.
    void (TONECOIL_EFFECT_CALL *process)(void* instance, float* const* channels, uint32_t frames);
    void (TONECOIL_EFFECT_CALL *release)(void* instance);
} tonecoil_effect_api_v1;

// Define TONECOIL_BUILD_EFFECT in a module. Query by stable UTF-8 ID.
// Unknown IDs return NULL. Descriptors and IDs live until library unload.
typedef const tonecoil_effect_api_v1* (TONECOIL_EFFECT_CALL *tonecoil_query_effect_v1_fn)(
    const char* effect_id);

// Optional after setup on the control thread. Omitted values default to zero.
// Return latency in host-rate samples and tail in seconds.
typedef uint32_t (TONECOIL_EFFECT_CALL *tonecoil_latency_samples_v1_fn)(void* instance);
typedef double (TONECOIL_EFFECT_CALL *tonecoil_tail_seconds_v1_fn)(void* instance);

// Optional choice query and setup, outside the audio callback.
// Keep UTF-8 IDs and indices stable. Omitted choices use default_index.
// The library owns the descriptors until unload.
typedef struct tonecoil_choice_spec_v1 {
    const char* id;
    const char* name;
    uint32_t item_count;
    uint32_t default_index;
    const char* const* items;
} tonecoil_choice_spec_v1;
typedef struct tonecoil_choice_value_v1 {
    const char* id;
    uint32_t index;
} tonecoil_choice_value_v1;
typedef const tonecoil_choice_spec_v1* (TONECOIL_EFFECT_CALL *tonecoil_choices_v1_fn)(
    const char* effect_id, uint32_t* count);
typedef void* (TONECOIL_EFFECT_CALL *tonecoil_setup_choices_v1_fn)(
    const char* effect_id, const tonecoil_audio_config_v1* config,
    const tonecoil_choice_value_v1* values, uint32_t count);
// Optional instance query for parameters whose defaults depend on other choices.
// Return 1 and set the effective index when handled, 0 to use the descriptor.
typedef int32_t (TONECOIL_EFFECT_CALL *tonecoil_current_choice_v1_fn)(
    void* instance, const char* key, uint32_t* index);

// Optional control query and setup. Values use descriptor units.
// Omitted controls inherit the profile. Overrides survive profile changes.
typedef struct tonecoil_control_spec_v1 {
    const char* id;
    const char* name;
    const char* unit;
    /* A zero step denotes a continuous control. */
    double minimum, maximum, step, default_value;
} tonecoil_control_spec_v1;
typedef struct tonecoil_control_value_v1 {
    const char* id;
    double value;
} tonecoil_control_value_v1;
typedef const tonecoil_control_spec_v1* (TONECOIL_EFFECT_CALL *tonecoil_controls_v1_fn)(
    const char* effect_id, uint32_t* count);
typedef void* (TONECOIL_EFFECT_CALL *tonecoil_setup_controls_v1_fn)(
    const char* effect_id, const tonecoil_audio_config_v1* config,
    const tonecoil_choice_value_v1* choices, uint32_t choice_count,
    const tonecoil_control_value_v1* values, uint32_t value_count);
// A control-thread query supplies a setter per visible numeric control.
// The setter runs before a block. It is bounded, allocation-free and preserves history.
typedef void (TONECOIL_EFFECT_CALL *tonecoil_apply_control_v1_fn)(void*, uint32_t, double);
typedef tonecoil_apply_control_v1_fn (TONECOIL_EFFECT_CALL *tonecoil_live_control_v1_fn)(void*, const char*, uint32_t*);

// Return 1 for an effective value, 0 to use the descriptor or -1 to hide
// an inapplicable control for this profile (for example a mono-only parameter).
typedef int32_t (TONECOIL_EFFECT_CALL *tonecoil_current_control_v1_fn)(
    void* instance, const char* key, double* value);
// Optional UI status. Returning 1 describes bypass in the current settings.
// The host continues calling process so that the DSP retains its timing.
typedef int32_t (TONECOIL_EFFECT_CALL *tonecoil_is_bypassed_v1_fn)(void* instance);

// Matching domain IDs and formats share a host-rate bridge. The ID versions
// conversion, channel mapping, FIFO timing and the native block contract.
// Callbacks are synchronous and borrow their buffers. Native stages use their
// prepared instances with no extra scheduling latency inside the domain.
typedef void (TONECOIL_EFFECT_CALL *tonecoil_domain_callback_v1)(
    void* context, float* const* audio, uint32_t frames);
typedef struct tonecoil_block_domain_api_v1 {
    uint32_t struct_size;
    const char* domain_id;
    uint32_t channels, frames;
    double sample_rate;
    void* (TONECOIL_EFFECT_CALL *create_bridge)(const tonecoil_audio_config_v1* host_config);
    void (TONECOIL_EFFECT_CALL *release_bridge)(void* bridge);
    uint32_t (TONECOIL_EFFECT_CALL *latency_samples)(void* bridge);
    void (TONECOIL_EFFECT_CALL *process_bridge)(void* bridge, float* const* host_audio,
        uint32_t frames, void* context, tonecoil_domain_callback_v1 callback);
    void (TONECOIL_EFFECT_CALL *process_native)(void* instance, float* const* audio, uint32_t frames);
} tonecoil_block_domain_api_v1;
typedef const tonecoil_block_domain_api_v1* (TONECOIL_EFFECT_CALL *tonecoil_block_domain_v1_fn)(
    const char* effect_id);

// Optional group setup exported by the first module. Call once after member setup,
// before audio. Members and IDs are borrowed for the call. Return 1 on success.
typedef struct tonecoil_domain_member_v1 {
    const char* effect_id;
    void* instance;
    void (TONECOIL_EFFECT_CALL *process_native)(void*, float* const*, uint32_t);
} tonecoil_domain_member_v1;
typedef int32_t (TONECOIL_EFFECT_CALL *tonecoil_prepare_block_group_v1_fn)(
    void* bridge, const tonecoil_domain_member_v1* members, uint32_t count);

TONECOIL_EFFECT_EXPORT const tonecoil_effect_api_v1* TONECOIL_EFFECT_CALL
tonecoil_query_effect_v1(const char* effect_id);

#ifdef __cplusplus
}
#endif

#endif

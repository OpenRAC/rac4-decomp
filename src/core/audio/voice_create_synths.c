/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0[0xA10];
    u8 fA10[0x140];
    u8 previous_levels[0x110];
    u8 previous_phases[0x110];
    u8 phases[0x1A0];
    u8 levels[0x1A0];
} VoiceScratch;

typedef struct {
    s32 phase_state;
    u8 *f4;
    u8 *f8;
    u8 *fC;
    u8 *f10;
    u8 *previous_levels;
    u8 *previous_phases;
    u8 *phases;
    u8 *levels;
    s32 f24;
    f32 f28;
    f32 pitch_factor;
    s32 pitch_offset_hz;
    f32 shift_scale;
    s16 shift_offset;
    s16 shift_start;
    f32 pitch_multiplier;
    f32 strength_gain;
    f32 f44;
    f32 time_stretch;
    f32 position;
    s32 f50;
    s32 f54;
    s32 f58;
    s16 is_first_half;
    s16 f5E;
    s16 f60;
    s16 f62;
    s32 f64;
    s32 channel_index;
    f32 previous_period;
    s32 f70;
} Channel;

extern void *(*voice_alloc[])(u32 count, u32 bytes);
extern s32 libc_memalign(s32, s32);
extern s32 voice_create_synth_phase(Channel *);
extern void *voice_clear_memory(void *, s32, s32);

/* Returns the channel with number i, or 0. */
static inline Channel *pick(s32 i, Channel *first, Channel *second, Channel *third) {
    return i == 0 ? first : i == 1 ? second : i == 2 ? third : 0;
}

/* Prepares the channel's work areas. Returns 1 on failure. */
static inline s32 fails(Channel *channel) {
    return voice_create_synth_phase(channel) != 0;
}

/* Allocates the three channels, gives each its work areas in the scratchpad and its buffer, and sets their defaults. Returns 1 on failure. */
s32 voice_create_synths(Channel **out0, Channel **out1, Channel **out2) {
    Channel *first;
    Channel *second;
    Channel *third;
    Channel *channel;
    VoiceScratch *buffers;
    s32 i;
    s32 enabled = 1;
    VoiceScratch *work;

    if (out0 == 0 || out1 == 0 || out2 == 0) {
        return 1;
    }
    *out0 = 0;
    *out1 = 0;
    *out2 = 0;
    first = voice_alloc[0](1, sizeof(Channel));
    if (first == 0) {
        return 1;
    }
    *out0 = first;
    second = voice_alloc[0](1, sizeof(Channel));
    if (second == 0) {
        return 1;
    }
    *out1 = second;
    third = voice_alloc[0](1, sizeof(Channel));
    if (third == 0) {
        return 1;
    }
    *out2 = third;
    buffers = (VoiceScratch *)libc_memalign(0x10, sizeof(VoiceScratch) * 3);
    if (buffers == 0) {
        return 1;
    }
    for (i = 0; i < 3; i++) {
        channel = pick(i, first, second, third);
        work = (VoiceScratch *)0x70000000 + i;
        channel->f4 = buffers[i].f0;
        channel->f8 = (u8 *)work;
        channel->fC = (u8 *)work;
        channel->f10 = (u8 *)work->fA10;
        channel->previous_levels = (u8 *)work->previous_levels;
        channel->previous_phases = (u8 *)work->previous_phases;
        channel->phases = (u8 *)work->phases;
        channel->levels = (u8 *)work->levels;
        if (fails(channel)) {
            return 1;
        }
        channel->f28 = 1.0f;
        channel->pitch_factor = 1.0f;
        channel->pitch_offset_hz = 0;
        channel->shift_scale = 1.0f;
        channel->shift_offset = 0;
        channel->shift_start = 0;
        channel->pitch_multiplier = 1.0f;
        channel->strength_gain = 1.0f;
        channel->f44 = 1.0f;
        channel->time_stretch = 1.0f;
        channel->position = 80.0f;
        channel->f54 = 0;
        channel->is_first_half = enabled;
        channel->f5E = 0;
        channel->f60 = 100;
        channel->f64 = 1;
        channel->channel_index = i;
        channel->previous_period = 100.0f;
    }
    voice_clear_memory(first->f4, 0, sizeof(VoiceScratch) * 3);
    return 0;
}

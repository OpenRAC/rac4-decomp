/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0[0xA10];
    u8 fA10[0x140];
    u8 fB50[0x110];
    u8 fC60[0x110];
    u8 fD70[0x1A0];
    u8 fF10[0x1A0];
} Work;

typedef struct {
    s32 f0;
    u8 *f4;
    u8 *f8;
    u8 *fC;
    u8 *f10;
    u8 *f14;
    u8 *f18;
    u8 *f1C;
    u8 *f20;
    s32 f24;
    f32 f28;
    f32 f2C;
    s32 f30;
    f32 f34;
    s16 f38;
    s16 f3A;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s16 f5C;
    s16 f5E;
    s16 f60;
    s16 f62;
    s32 f64;
    s32 f68;
    f32 f6C;
    s32 f70;
} Channel;

extern void *(*voice_alloc[])(u32 count, u32 bytes);
extern s32 func_0011EF00(s32, s32);
extern s32 voice_create_synth_phase(Channel *);
extern void *func_001480F8(void *, s32, s32);

/* Returns the channel with number i, or 0. */
static inline Channel *pick(s32 i, Channel *first, Channel *second, Channel *third) {
    return i == 0 ? first : i == 1 ? second : i == 2 ? third : 0;
}

/* Prepares the channel's work areas. Returns 1 on failure. */
static inline s32 fails(Channel *channel) {
    return voice_create_synth_phase(channel) != 0;
}

/* Allocates the three channels, gives each its work areas in the scratchpad and its buffer, and sets their defaults. Returns 1 on failure. */
s32 func_00150B78(Channel **out0, Channel **out1, Channel **out2) {
    Channel *first;
    Channel *second;
    Channel *third;
    Channel *channel;
    Work *buffers;
    s32 i;
    s32 enabled = 1;
    Work *work;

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
    buffers = (Work *)func_0011EF00(0x10, sizeof(Work) * 3);
    if (buffers == 0) {
        return 1;
    }
    for (i = 0; i < 3; i++) {
        channel = pick(i, first, second, third);
        work = (Work *)0x70000000 + i;
        channel->f4 = buffers[i].f0;
        channel->f8 = (u8 *)work;
        channel->fC = (u8 *)work;
        channel->f10 = (u8 *)work->fA10;
        channel->f14 = (u8 *)work->fB50;
        channel->f18 = (u8 *)work->fC60;
        channel->f1C = (u8 *)work->fD70;
        channel->f20 = (u8 *)work->fF10;
        if (fails(channel)) {
            return 1;
        }
        channel->f28 = 1.0f;
        channel->f2C = 1.0f;
        channel->f30 = 0;
        channel->f34 = 1.0f;
        channel->f38 = 0;
        channel->f3A = 0;
        channel->f3C = 1.0f;
        channel->f40 = 1.0f;
        channel->f44 = 1.0f;
        channel->f48 = 1.0f;
        channel->f4C = 80.0f;
        channel->f54 = 0;
        channel->f5C = enabled;
        channel->f5E = 0;
        channel->f60 = 100;
        channel->f64 = 1;
        channel->f68 = i;
        channel->f6C = 100.0f;
    }
    func_001480F8(first->f4, 0, sizeof(Work) * 3);
    return 0;
}

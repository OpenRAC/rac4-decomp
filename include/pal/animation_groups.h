#ifndef PAL_ANIMATION_GROUPS_H
#define PAL_ANIMATION_GROUPS_H

#include "vu0.h"

typedef struct {
    s32 id, index;
    u8 pad08[8];
    vu0_q vector;
    f32 phase, amplitude;
    u8 pad28[8];
} AnimationEntry;

typedef struct {
    u8 pad00[0x24];
    s32 count;
    AnimationEntry *entries;
    u8 pad2C[4];
} AnimationGroup;

typedef struct {
    s32 count;
    AnimationEntry *entries;
} CompactAnimationGroup;

typedef struct {
    u8 pad00[0x34];
    s32 count;
    AnimationGroup *groups;
    f32 rise, fall;
    u8 pad44[0x24];
    s32 compactCount;
    CompactAnimationGroup *compactGroups;
    f32 compactRise, compactFall;
} AnimationConfig;

typedef struct {
    u8 pad00[0x60];
    vu0_q vector;
    u8 pad70[0x10];
} AnimationSlot;

/* The slot array follows this 0x1E0-byte header. */
typedef struct {
    u8 pad00[0x170];
    u8 *object;
    AnimationConfig *config;
    u8 pad178[8];
    s32 mode, compactMode;
    u8 pad188[0x10];
    f32 weight, compactWeight, phase;
    u8 pad1A4[0x3C];
} AnimationState;

extern f32 func_00454158(f32);
extern void func_L01_0059F8F8(u8 *, u8 *, s32, f32, f32);

#endif

/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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

extern f32 math_sin(f32);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);

/* Modes 0 and 2 hold the last weight for the larger group records. */
void carrier_animate_joints(void *unused, AnimationState *s)
{
    AnimationConfig *cfg = s->config;
    AnimationGroup *group;
    s32 i;

    (void)unused;
    switch (s->mode) {
    case 3:
        s->weight -= cfg->fall;
        if (s->weight <= 0.0f)
            s->mode = 0;
        s->weight = s->weight > 0.0f ? s->weight : 0.0f;
        break;
    case 1:
        s->weight += cfg->rise;
        if (s->weight >= 1.0f)
            s->mode = 2;
        s->weight = s->weight < 1.0f ? s->weight : 1.0f;
        break;
    case 2:
        break;
    case 0:
        break;
    }
    group = cfg->groups;
    for (i = 0; i < cfg->count; i++, group++) {
        AnimationEntry *entry;
        s32 j;
        if (!group->count)
            continue;
        entry = group->entries;
        for (j = 0; j < group->count; j++, entry++) {
            AnimationSlot *slot = (AnimationSlot *)(s + 1) + entry->index;
            f32 wave = math_sin(s->phase + entry->phase);
            f32 gain = s->weight * (wave * entry->amplitude + 1.0f);
            slot->vector = vu0_scale_f(entry->vector, gain);
            joint_layer_update(s->object, (u8 *)slot, entry->id, 0.03f, 0.3f);
        }
    }
}

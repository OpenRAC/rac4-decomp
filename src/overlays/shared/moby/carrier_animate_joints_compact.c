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

/* The caller passes the object and its state. Each group selects slots
 * in the array following the state and modulates them with a sine wave. */
void carrier_animate_joints_compact(void *unused, AnimationState *s)
{
    AnimationConfig *cfg = s->config;
    CompactAnimationGroup *group;
    s32 i;

    (void)unused;
    switch (s->compactMode) {
    case 3:
        s->compactWeight -= cfg->compactFall;
        if (s->compactWeight <= 0.0f)
            s->compactMode = 0;
        s->compactWeight = s->compactWeight > 0.0f ? s->compactWeight : 0.0f;
        break;
    case 0:
        s->compactWeight = 0.0f;
        break;
    case 1:
        s->compactWeight += cfg->compactRise;
        if (s->compactWeight >= 1.0f)
            s->compactMode = 2;
        s->compactWeight = s->compactWeight < 1.0f ? s->compactWeight : 1.0f;
        break;
    case 2:
        s->compactWeight = 1.0f;
        break;
    }
    group = cfg->compactGroups;
    for (i = 0; i < cfg->compactCount; i++, group++) {
        AnimationEntry *entry;
        s32 j;
        if (!group->count)
            continue;
        entry = group->entries;
        for (j = 0; j < group->count; j++, entry++) {
            AnimationSlot *slot = (AnimationSlot *)(s + 1) + entry->index;
            f32 wave = math_sin(s->phase + entry->phase);
            f32 gain = s->compactWeight * (wave * entry->amplitude + 1.0f);
            slot->vector = vu0_scale_f(entry->vector, gain);
            joint_layer_update(s->object, (u8 *)slot, entry->id, 0.03f, 0.3f);
        }
    }
}

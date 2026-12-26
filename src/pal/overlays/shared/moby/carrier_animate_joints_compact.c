/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "pal/animation_groups.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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
            joint_layer_update(s->object, (u8 *)slot, entry->id, 0.0432f, 0.43200004f);
        }
    }
}

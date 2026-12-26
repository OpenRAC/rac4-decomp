/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "pal/animation_groups.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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
            joint_layer_update(s->object, (u8 *)slot, entry->id, 0.0432f, 0.43200004f);
        }
    }
}

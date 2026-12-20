/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "pal/animation_groups.h"

/* Modes 0 and 2 hold the last weight for the larger group records. */
void func_L01_00490428(void *unused, AnimationState *s)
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
            f32 wave = func_00454158(s->phase + entry->phase);
            f32 gain = s->weight * (wave * entry->amplitude + 1.0f);
            slot->vector = vu0_scale_f(entry->vector, gain);
            func_L01_0059F8F8(s->object, (u8 *)slot, entry->id, 0.0432f, 0.43200004f);
        }
    }
}

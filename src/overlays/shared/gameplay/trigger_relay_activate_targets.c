#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void platform_set_mode(void *object, s32 value, f32 timer);
extern void moby_set_switch(void *, s16);
extern s32 moby_array_short;
extern s32 moby_group_last_index_short;
extern u16 *moby_group_lists_short[];

typedef struct {
    s32 groups[4];
    s32 targets[8];
    s32 pad30[4];
    s32 value;
} TriggerRelayVars;

/* updates the active entries of an object's slot list, then recurses on child objects */
void trigger_relay_activate_targets(void *moby) {
    s32 i;
    s32 j;
    TriggerRelayVars *pvars;
    s32 *q;
    u16 *p;
    u8 *member;
    u8 *target;
    s32 target_index;
    s32 class_id;

    pvars = *(TriggerRelayVars **)((u8 *)moby + 0xAC);
    for (i = 0; i < 4; i++) {
        if (pvars->groups[i] != -1) {
            p = moby_group_lists_short[pvars->groups[i]];
            while ((pvars->groups[i] & 0xFF) != 0xFF && pvars->groups[i] <= moby_group_last_index_short && p != 0) {
                if (((s16 *)p)[-1] < 0 && p != moby_group_lists_short[pvars->groups[i]]) break;
                member = (u8 *)(moby_array_short + ((*p & 0x7FFF) << 8));
                if (member == 0) break;
                p++;
                platform_set_mode(member, pvars->value, 0.0f);
            }
        }
    }
    q = pvars->targets;
    for (j = 0; j < 8; j++) {
        target_index = *q++;
        if (target_index != -1) {
            target = (u8 *)((target_index << 8) + moby_array_short);
            class_id = *(s16 *)(target + 0xBC);
            if (class_id == 0x20F0) {
                platform_set_mode(target, pvars->value, 0.0f);
            } else if (class_id == 0x24AE) {
                moby_set_switch(target, -1);
            } else if (class_id == 0x2140) {
                trigger_relay_activate_targets(target);
            }
        }
    }
}

#include "common.h"
#include "names/levels.h"

extern void moby_set_state_level(void *, s32, s32);
extern void moby_group_set_triggered(s32, s32);

/* Apply each valid enabled-state list, then enter state three. */
void area_trigger_leave_l13(void *object) {
    u8 *state = *(u8 **)((u8 *)object + 0xAC);
    s32 value;
    value = *(s32 *)(state + 0x8);
    if (value >= 0) moby_group_set_triggered(value, 1);
    value = *(s32 *)(state + 0xC);
    if (value >= 0) moby_group_set_triggered(value, 0);
    value = *(s32 *)(state + 0x10);
    if (value >= 0) moby_group_set_triggered(value, 1);
    value = *(s32 *)(state + 0x14);
    if (value >= 0) moby_group_set_triggered(value, 0);
    moby_set_state_level(object, 3, -1);
}

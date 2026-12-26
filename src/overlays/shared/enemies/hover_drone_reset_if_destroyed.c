#include "common.h"
#include "names/levels.h"

extern void hover_drone_reset();
extern s64 hover_drone_is_destroyed(void *object);
extern s32 spawn_effect_class_dispatch(s32 unused0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u8 D_222B20[];

/* Runs the object's update when its +0x410 flag is set and `hover_drone_is_destroyed` is non-zero, then calls 004B6BA8 and, unless +0x60D is set, 00550790. */
void hover_drone_reset_if_destroyed(void *arg0) {
    u8 *temp_s1;

    temp_s1 = *(u8 **)((u8 *)arg0 + 0xAC);
    if (*(s32 *)(temp_s1 + 0x410) != 0 && hover_drone_is_destroyed(arg0) != 0) {
        hover_drone_reset(arg0);
        if (temp_s1[0x60D] == 0) {
            spawn_effect_class_dispatch((s32)D_222B20, (s32)arg0, (s32)((u8 *)arg0 + 0x10), (s32)((u8 *)arg0 + 0xF0), 0, 0, 0);
        }
    }
}

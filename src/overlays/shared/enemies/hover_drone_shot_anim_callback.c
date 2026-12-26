#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005BC9B8(void *);
extern void func_L00_005F6C28(void *, int, int);
extern void hover_drone_fire_glow_shot(void *);
extern void hover_drone_start_default(void *);

/* Handles messages 0 and 3 (reset and notify the sub-object), and message 2 when the halfword at 0x5E6 is not positive. */
s32 hover_drone_shot_anim_callback(void *arg0, s32 arg1) {
    unsigned char *state = *(unsigned char **)((char *)arg0 + 0xAC);

    switch (arg1) {
    case 0:
    case 3:
        hover_drone_fire_glow_shot(arg0);
        func_L00_005BC9B8(state + 0x5E6);
        break;
    case 2:
        if (*(s16 *)(state + 0x5E6) <= 0) {
            func_L00_005F6C28(arg0, 5, 0);
            hover_drone_start_default(arg0);
        }
        break;
    }
    return 1;
}

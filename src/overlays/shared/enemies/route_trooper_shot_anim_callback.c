#include "common.h"
#include "names/levels.h"

extern s32 func_L00_0066D220(s32, s32, void *);
extern void route_trooper_fire_exploding_shot(void *);
extern void route_trooper_finish_attack(void *);

// Handle message 2 (notify, reset, clear linked flag) or 4 for this object.
s32 route_trooper_shot_anim_callback(void *arg0, s32 arg1) {
    u8 *linked = *(u8 **)((u8 *)arg0 + 0xAC);

    switch (arg1) {
    case 2:
        func_L00_0066D220(0x14, 0, arg0);
        route_trooper_fire_exploding_shot(arg0);
        linked[0x688] = 0;
        break;
    case 4:
        route_trooper_finish_attack(arg0);
        break;
    }
    return 1;
}

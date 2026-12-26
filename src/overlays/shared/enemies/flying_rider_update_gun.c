#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern s32 func_004F2518(void);
extern void func_L00_005B0038(void *, void *, s32);
extern s32 func_L00_005FC990(void *);
extern s64 flying_rider_is_destroyed(u8 *object);
extern void gun_draw_muzzle_pulses();
extern s32 draw_callbacks_short;

/* Run 004F2518, then unless 004F32E0 says so, set state 2 on the object at arg0+0xAC, call 005FC990 and queue 004F3320. */
void flying_rider_update_gun(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    func_004F2518();
    if (flying_rider_is_destroyed(arg0) == 0) {
        s1[0x85] = 2;
        func_L00_005FC990(arg0);
        func_L00_005B0038(&draw_callbacks_short, gun_draw_muzzle_pulses, (s32)arg0);
    }
}

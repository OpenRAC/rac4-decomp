/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(void *);
extern void moby_start_action_pal(u8 *, s32, void *, s32, s32, s32, f32);
extern f32 lerp_float_pal(f32 first, f32 last, f32 fraction);
extern s32 trooper_detonate_action(u8 *, s32);

s32 trooper_fuse_action(u8 *arg0, s32 arg1) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    switch (arg1) {
    case 0:
        *(s32 *)(vars + 0x4B4) = 0x25;
        break;
    case 1:
        if (timer_tick_pal(vars + 0x4B4) != 0) {
            moby_start_action_pal(arg0, 4, (void *)trooper_detonate_action, 0, 0, 0, 0.0f);
        }
        if (*(s32 *)(vars + 0x4B4) < 0x11) {
            f32 r = (f32)*(s32 *)(vars + 0x4B4) / 17.0f;
            *(f32 *)(arg0 + 0x70) = *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24)
                * lerp_float_pal(1.0f, 1.5f, 1.0f - r);
        }
        break;
    case 2:
        break;
    }
    return 1;
}

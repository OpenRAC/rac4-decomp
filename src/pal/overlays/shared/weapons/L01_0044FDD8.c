#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 draw_camera;
extern f32 D_L01_003A6910[];

typedef struct {
    u8 pad00[0x34];
    s32 duration;
    u8 pad38[0x18];
    f32 reciprocal;
} TimedTransition;

extern void func_L01_0055D1C8(void *, TimedTransition **, s32);
extern void trail_draw(void *, void *);

/* Scale two transition parameters and draw the active effect. */
void func_L01_0044FDD8(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if ((*(u16 *)((u8 *)moby + 0x34) & 1) == 0 && *((u8 *)moby + 0x23) != 0) {
        if (*((u8 *)moby + 0x20) == 2) {
            func_L01_0055D1C8(&draw_camera, (TimedTransition **)(vars + 0x380), 0x25);
        } else {
            func_L01_0055D1C8(&draw_camera, (TimedTransition **)(vars + 0x380), 0x11);
        }
        D_L01_003A6910[5] = *(f32 *)(vars + 0x340) * 0.3f;
        D_L01_003A6910[7] = *(f32 *)(vars + 0x340) * 0.1f;
        trail_draw(&draw_camera, vars + 0x380);
    }
}

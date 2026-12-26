#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 draw_camera;
extern f32 flail_trail_style[];

typedef struct {
    u8 pad00[0x34];
    s32 duration;
    u8 pad38[0x18];
    f32 reciprocal;
} TimedTransition;

extern void flail_trail_set_duration(void *, TimedTransition **, s32);
extern void trail_draw(void *, void *);

/* Scale two transition parameters and draw the active effect. */
void flail_draw_trail(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if ((*(u16 *)((u8 *)moby + 0x34) & 1) == 0 && *((u8 *)moby + 0x23) != 0) {
        if (*((u8 *)moby + 0x20) == 2) {
            flail_trail_set_duration(&draw_camera, (TimedTransition **)(vars + 0x380), 0x25);
        } else {
            flail_trail_set_duration(&draw_camera, (TimedTransition **)(vars + 0x380), 0x11);
        }
        flail_trail_style[5] = *(f32 *)(vars + 0x340) * 0.3f;
        flail_trail_style[7] = *(f32 *)(vars + 0x340) * 0.1f;
        trail_draw(&draw_camera, vars + 0x380);
    }
}

/* cflags: -mno-split-addresses -Wuninitialized */
#include "pal/decomp.h"
#include "names/level_41.h"
#include "names/levels.h"
typedef long long s128; typedef unsigned long long u128;
void light_disc_draw(void * arg0, float arg1);
int func_004D4480(void * arg0, int arg1, float arg2, float arg3);
extern u8 draw_camera[];
/* Draws the disc with a fade of 1 minus the timer value, when the sphere is visible. */
void drop_beam_draw_fade_out(void *moby) {
    void *vars;

    vars = M2C_FIELD(moby, void **, 0xAC);
    if ((vars != NULL) && (func_004D4480(draw_camera, vars + 0x20, (f32) M2C_FIELD(moby, s16 *, 0x32), 2.0f * M2C_FIELD(vars, f32 *, 0x4)) != -1)) {
        light_disc_draw(moby, 1.0f - M2C_FIELD(vars, f32 *, 0));
    }
}

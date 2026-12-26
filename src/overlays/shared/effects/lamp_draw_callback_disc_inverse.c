/* cflags: -mno-split-addresses -Wuninitialized */
#include "pal/decomp.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef long long s128; typedef unsigned long long u128;
void lamp_draw_disc(void * arg0, float arg1);
int func_0055A670(void * arg0, int arg1, float arg2, float arg3);
extern u8 draw_camera[];
/* When the lamp is in view, draws only its disc, with fade equal to 1 minus the value at
   pvars+8. */
void lamp_draw_callback_disc_inverse(void *moby) {
    void *vars;

    vars = M2C_FIELD(moby, void **, 0xAC);
    if ((vars != NULL) && (func_0055A670(draw_camera, vars + 0x20, (f32) M2C_FIELD(moby, s16 *, 0x32), 2.0f * M2C_FIELD(vars, f32 *, 0xC)) != -1)) {
        lamp_draw_disc(moby, 1.0f - M2C_FIELD(vars, f32 *, 8));
    }
}

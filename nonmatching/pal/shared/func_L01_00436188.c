/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 0/340 after relocation masking. Interface or input assumptions under review.
 * Resolve the integer and floating parameter order with the declaration of func_L00_00582750.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00436188 nonmatching/pal/shared/func_L01_00436188.c --diff
 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
typedef struct {
    u8 pad[0x1c];
    int timer;
} State;
typedef struct {
    u8 pad[0x10];
    vu0_q pos;
    u8 rest[0x8c];
    State *state;
    u8 gap[0x10];
    vu0_q axes[3];
} Obj;
extern void func_L00_00582750(vu0_q *, vu0_q, f32, f32, u32, int, int, int);
extern void func_L01_00434C78(Obj *);
void func_L01_00436188(Obj *o) {
    f32 width;
    f32 t = o->state->timer / 20.0f;
    f32 fade = 1.0f - t;
    vu0_q *axes = o->axes;
    vu0_q p = vu0_add_xyz(vu0_scale_xyz(axes[2], vu0_scalar((s32)0xbf333333)), o->pos);
    u32 color = ee_rgb(5, 5, 48) | ((u32)(int)(t * 47.0f) << 24);
    width = fade * 1.7f + 0.4f;
    func_L00_00582750(axes, p, fade * 9.0f, fade * 0.7f + 0.3f, color, 43, 10, 0);
    func_L00_00582750(axes, p, fade * 18.0f, width, color, 43, 10, 0);
    func_L01_00434C78(o);
}

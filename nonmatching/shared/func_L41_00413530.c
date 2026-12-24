/* Not matching yet: SIZE ours 528 / disc 520 (tools/try_func.py func_L41_00413530 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct { s32 a, b; } Colors;
extern Colors D_003815D0[];
extern s32 D_0021DDB8;
extern f32 D_00221350;
extern f32 D_00221354;
extern s32 D_00221358;
extern s32 D_0022135C;
__asm__(".extern D_00221350, 4");
__asm__(".extern D_00221354, 4");
__asm__(".extern D_00221358, 4");
__asm__(".extern D_0022135C, 4");
extern s32 func_L41_00411448(void *);
extern s32 func_L41_004114A8(void *);
extern s32 func_00453C68(s32, s32, f32);
extern void func_L01_005C9898(void *, s32, u8, s32, s32, s32, s32, s32, f32);

/* Draws four rotating sparkles around a structure. */
void func_L41_00413530(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Colors *colors;
    vu0_q centre;
    vu0_q offset;
    s32 i;

    if (func_L41_00411448(moby)) {
        colors = &D_003815D0[*(s32 *)(vars + 0xEC)];
    } else {
        if (!func_L41_004114A8(moby)) {
            return;
        }
        colors = &D_003815D0[*(s32 *)(vars + 0xF0)];
    }
    if (*(vu0_q **)(vars + 0xE8) != 0) {
        centre = vu0_scale_xyz(**(vu0_q **)(vars + 0xE8), vu0_const_x(0x3A800000));
    } else {
        offset = vu0_resize(*(vu0_q *)(moby + 0xE0), 0.75f);
        centre = vu0_add_xyz(*(vu0_q *)(moby + 0x10), offset);
    }
    for (i = 0; i < 4; i++) {
        s32 col;
        s32 a;
        f32 d;

        d = 0.5f - (f32)(0xFF - ((D_0021DDB8 + i * 0x14) & 0xFF)) / 255.0f;
        d = fabs_asm(d);
        col = func_00453C68(colors->a, colors->b, d);
        a = (u8)D_0021DDB8;
        if (i & 2) {
            a <<= 1;
        }
        if (i & 1) {
            a = 0xFF - a;
        }
        func_L01_005C9898(&centre, col, a, D_0022135C, D_00221358, 2, 0, 0,
                          (D_00221350 + (f32)i * D_00221354) * (*(f32 *)(moby + 0x70) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)));
    }
}

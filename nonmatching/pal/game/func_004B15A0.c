/* cflags: @divpad -ffast-math */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_00498670 declared (f32 *, s32, f32, s32), the float third.
 * src/game/00498670.c defines it (f32 *, s32, s32, f32); with that order the arguments load in
 * a different order and the result is BYTES 6/608 (2 words differ).
 * Reproduce: python3 tools/check_func.py --version pal func_004B15A0 nonmatching/pal/game/func_004B15A0.c --diff
 */
#include "common.h"
#include "pal/menu_context.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s32 f0;
    f32 f4;
    u8 pad8[0x14];
    s32 f1C;
    s32 f20;
    s32 f24[3];
    u8 pad30[4];
} Type1;

typedef struct {
    u8 pad0[0x10];
    s32 f10[3];
} Type2;

extern Type1 D_003096D0[];
extern Type2 D_003D1B38[];

extern void func_004B01F0(u8 **arg0, u8 **arg1);
extern u32 func_00499650(s32 row, s32 column);
extern f32 func_004756D0(f32 a, f32 b, f32 t);
extern s32 func_00498670(f32 *a, s32 b, f32 x, s32 c);
extern s32 func_00454480(s32, s32, f32);
extern s32 func_00505328(s32 handle, u32 value);

/* Sets the colour of the three entries of both players: dim when the entry is empty, a
 * timed blend for the current one (D_003096D0[i].f1C) and a fading highlight for the
 * previous one (D_003096D0[i].f20, cleared to -1 when its fade reaches 0). */
void func_004B15A0(void)
{
    u8 *objs[2];
    s32 i;
    s32 j;
    u32 color;
    f32 value;

    func_004B01F0(&objs[0], &objs[1]);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (D_003096D0[i].f24[j] != 0) {
                if (j == D_003096D0[i].f1C) {
                    u32 target;
                    f32 t;

                    color = func_00499650(*(s32 *)objs[i], 2);
                    target = func_00499650(*(s32 *)objs[i], 3);

                    value = 5.0f;
                    t = (f32)D_003096D0[i].f0 / value;
                    t = MIN(t, 1.0f);
                    t = MAX(t, 0.0f);
                    color = func_00498670(&D_003096D0[i].f4, color,
                                          func_004756D0(0.2f, 0.02f, t), target);
                } else if (j == D_003096D0[i].f20) {
                    value = D_003096D0[i].f4 - 0.02f;
                    D_003096D0[i].f4 = value;
                    if (value <= 0.0f) {
                        D_003096D0[i].f4 = 0.0f;
                        D_003096D0[i].f20 = -1;
                    }
                    color = func_00454480(func_00499650(*(s32 *)objs[i], 3), 0x80FFFFFF,
                                          MIN(D_003096D0[i].f4, 1.0f));
                } else {
                    color = func_00499650(*(s32 *)objs[i], 3);
                }
            } else {
                color = func_00499650(*(s32 *)objs[i], 2);
            }
            func_00505328(func_004A1A60(&D_L00_002228A8, D_003D1B38[i].f10[j]), color);
        }
    }
}

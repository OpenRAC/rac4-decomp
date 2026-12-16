/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 8/744 (6 words differ).
 * First differing words at +0xCC, +0xD4, +0x104, +0x110.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0042B1F8 nonmatching/pal/shared/func_L01_0042B1F8.c --diff
 */
#include "vu0.h"
#include "ee_color.h"
typedef struct {
    u8 pad[0xac];
    u8 *data;
} Object;
typedef struct {
    u8 pad[0x24];
    f32 scale;
} Config;
typedef struct {
    u8 pad[0x24];
    Config *config;
    u8 rest[0x48];
    f32 scale;
} Effect;
typedef struct {
    u32 c[4];
} Colors;
f32 D_002212CC = 0;
f32 D_002212D0 = 0;
f32 D_002212D4 = 0;
f32 D_00222C8C = 0;
int D_002212D8 = 0;
int D_002212DC = 0;
int D_002212E0 = 0;
int D_002212E4 = 0;
extern vu0_q D_00223AD0;
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern vu0_q func_004FF8C0(f32, f32, f32, vu0_q *);
extern int func_00472E40(int);
extern int func_00472E70(int, int);
extern Effect *func_00422C48(void *, vu0_q *, int, int, int, u32, Colors *, int, int, int, f32, f32);
void func_L01_0042B1F8(Object *obj) {
    vu0_q v;
    Colors colors, tmp;
    int x = 0, y = 0;
    u8 *p = obj->data;
    Effect *e;
    f32 speed = func_00472EB8(10, 20) * 0.0200000014f * D_002212CC;
    f32 angle = func_00472F70();
    f32 a, b, g, r;
    f32 tilt = func_00472EB8(0.436332315f, 0.785398163f);
    v = func_004FF8C0(speed, angle, tilt, &D_00223AD0);
    a = D_002212E4;
    b = D_002212E0;
    g = D_002212DC;
    r = D_002212D8;
    tmp.c[0] = ((int)(a) << 24) | ((int)(b) << 16) | ((int)(g) << 8) | ((int)(r));
    tmp.c[1] = ((int)(a * .75f) << 24) | ((int)(b * .75f) << 16) | ((int)(g * .75f) << 8) | ((int)(r * .75f));
    tmp.c[2] = ((int)(a * .5f) << 24) | ((int)(b * .5f) << 16) | ((int)(g * .5f) << 8) | ((int)(r * .5f));
    tmp.c[3] = ((int)(a * .25f) << 24) | ((int)(b * .25f) << 16) | ((int)(g * .25f) << 8) | ((int)(r * .25f));
    colors = tmp;
    if (func_00472E40(3) && D_00222C8C < 0.8f) {
        y = 1;
        x = 2;
    }
    e = func_00422C48(p + 16, &v, func_00472E70(100, 125), x, y, ee_alpha(128) | ee_rgb(80, 72, 64), &colors,
                      0, 50, 120, 1.0f, 14.6f);
    if (e)
        e->scale = e->config->scale * func_00472EB8(D_002212D0, D_002212D4);
}

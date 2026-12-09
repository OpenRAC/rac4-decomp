/* SIZE ours 552 / disc 584: the vertex block and color/UV setup use different schedules.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L41_00449608 nonmatching/shared/func_L41_00449608.c --diff
 */
#include "vu0.h"

typedef struct {
    vu0_q *vertices;
    u32 *colors;
    f32 (*uv)[2];
} Type1;

typedef struct {
    u8 f0[8];
    u32 scaleBits;
    u8 fC[0x10];
    s32 palette;
    u8 f20[0x10];
    vu0_q *target;
} Type2;

typedef struct {
    u8 f0[0xAC];
    Type2 *state;
} Type3;

extern Type1 D_00222590;
extern s32 D_0021DDB8[];
extern u32 D_003980C8[][2];
extern f32 D_00388940[][2];
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044DAB0(void *, s32);

void func_L41_00449608(Type3 *object) {
    Type2 *state = object->state;
    const vu0_q *target;
    vu0_q *vertices;
    u32 colors[2];
    f32 phase;
    s32 i;

    func_0044D538(&D_00222590, 77);
    target = state->target;
    vertices = D_00222590.vertices;
    __asm__(
        "qmtc2 %6, $vf4\n\t"
        "lqc2 $vf1, %4\n\t"
        "lqc2 $vf2, %5\n\t"
        "vmulx.xyz $vf1, $vf1, $vf4x\n\t"
        "lqc2 $vf3, %7\n\t"
        "vadd.xyz $vf2, $vf2, $vf1\n\t"
        "vmulx.xyz $vf3, $vf3, $vf4x\n\t"
        "vmove.xyzw $vf1, $vf2\n\t"
        "vadd.xyz $vf1, $vf1, $vf3\n\t"
        "vsub.xyz $vf2, $vf2, $vf3\n\t"
        "sqc2 $vf1, %0\n\t"
        "sqc2 $vf2, %1\n\t"
        "lqc2 $vf2, %5\n\t"
        "vmove.xyzw $vf1, $vf2\n\t"
        "vadd.xyz $vf1, $vf1, $vf3\n\t"
        "vsub.xyz $vf2, $vf2, $vf3\n\t"
        "sqc2 $vf1, %2\n\t"
        "sqc2 $vf2, %3"
        : "=m"(vertices[0]), "=m"(vertices[1]), "=m"(vertices[2]), "=m"(vertices[3])
        : "m"(target[14]), "m"(target[1]), "r"(state->scaleBits), "m"(target[13]));
    colors[0] = (D_003980C8[state->palette][0] & 0xFFFFFF) | 0x1F000000;
    colors[1] = (D_003980C8[state->palette][1] & 0xFFFFFF) | 0x1F000000;
    phase = (f32)(D_0021DDB8[0] % 180) / 180.0f;
    func_0044D2B8(&D_00222590, 1, 1, 1);
    for (i = 0; i < 4; i++) {
        D_00222590.colors[i] = colors[1];
    }
    for (i = 0; i < 4; i++) {
        D_00222590.uv[i][0] = D_00388940[12 + i][0] + 0.0f;
        D_00222590.uv[i][1] = D_00388940[12 + i][1] + phase;
    }
    func_0044DAB0(&D_00222590, 1);
    for (i = 0; i < 4; i++) {
        D_00222590.uv[i][0] = D_00388940[16 + i][0] + 0.0f;
        D_00222590.uv[i][1] = D_00388940[16 + i][1] + phase;
    }
    func_0044DAB0(&D_00222590, 1);
}

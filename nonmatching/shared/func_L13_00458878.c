/* cflags: -mno-split-addresses -mvu0-use-vf0-vf5 */
/* SIZE ours 604 / disc 612. Different VU0 temporary spills and corner/texture-coordinate scheduling.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L13_00458878 nonmatching/shared/func_L13_00458878.c --diff
 */
#include "vu0.h"

typedef struct {
    vu0_q *vertices;
    u32 *colours;
    f32 (*uv)[2];
} DrawContext;

extern DrawContext D_00222710;
extern u8 *D_002229A0[];
extern s32 D_0021DE10;
extern s32 D_0021DDB8;
extern const f32 D_L13_003A6570[][2];
extern void func_0044D2B8(DrawContext *, s32, s32, s32);
extern void func_0044D538(DrawContext *, s32);
extern void func_0044DAB0(DrawContext *, s32);

void func_L13_00458878(u8 *object)
{
    s32 index = **(s32 **)(object + 0xAC);
    const vu0_q *basis = (const vu0_q *)(D_002229A0[0] + index * 0x80);
    vu0_q axis_y = basis[1];
    vu0_q axis_z = basis[2];
    vu0_q centre;
    vu0_q corner;
    f32 scroll;
    u32 colour;
    s32 i;

    func_0044D2B8(&D_00222710, 1, 1, 1);
    func_0044D538(&D_00222710, 13);
    switch (D_0021DE10) {
    case 13:
    case 33:
    case 53:
    case 73:
        colour = 0xB0151515;
        break;
    default:
        colour = 0x90151515;
        break;
    }
    D_00222710.colours[0] = colour;
    D_00222710.colours[1] = colour;
    D_00222710.colours[2] = colour;
    D_00222710.colours[3] = colour;

    centre = basis[3];
    __asm__("vadd.xyz %0, %0, %1" : "+j"(centre) : "j"(axis_z));
    corner = centre;
    __asm__("vadd.xyz %0, %0, %1" : "+j"(corner) : "j"(axis_y));
    D_00222710.vertices[0] = corner;
    __asm__("vsub.xyz %0, %0, %1" : "+j"(centre) : "j"(axis_y));
    D_00222710.vertices[1] = centre;
    centre = basis[3];
    __asm__("vsub.xyz %0, %0, %1" : "+j"(centre) : "j"(axis_z));
    corner = centre;
    __asm__("vadd.xyz %0, %0, %1" : "+j"(corner) : "j"(axis_y));
    D_00222710.vertices[2] = corner;
    __asm__("vsub.xyz %0, %0, %1" : "+j"(centre) : "j"(axis_y));
    D_00222710.vertices[3] = centre;

    scroll = (f32)(D_0021DDB8 % 180) / 180.0f;
    for (i = 0; i < 4; i++) {
        D_00222710.uv[i][0] = D_L13_003A6570[i + 12][0] + scroll;
        D_00222710.uv[i][1] = D_L13_003A6570[i + 12][1] + 0.0f;
    }
    func_0044DAB0(&D_00222710, 1);
    for (i = 0; i < 4; i++) {
        D_00222710.uv[i][0] = D_L13_003A6570[i + 16][0] - scroll;
        D_00222710.uv[i][1] = D_L13_003A6570[i + 16][1] + 0.0f;
    }
    func_0044DAB0(&D_00222710, 1);
}

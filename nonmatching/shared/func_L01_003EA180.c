/* cflags: -mvu0-use-vf0-vf2 */
/* NTSC-U: SIZE ours 184 / disc 164.
 * The later VU inputs spill to the stack instead of loading directly.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_003EA180 nonmatching/shared/func_L01_003EA180.c --diff
 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x44];
    s32 f44;
    u8 pad48[4];
    u32 f4C;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type1 *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Type2;

extern u8 D_00222B28[];
extern s32 func_0047ED10(s32);
extern void func_L00_005B7820(void *, vu0_q *, s32, s32, s32, s32, f32);

/* Passes the scaled basis and position to the rendering helper. */
void func_L01_003EA180(Type2 *obj)
{
    vu0_q transform[4];
    vu0_q scale;
    Type1 *state = obj->fAC;
    s32 color = 0x30102030;

    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(state->f4C));
    __asm__("vmulx.xyz %0, %1, %2x"
            : "=j"(transform[0]) : "0"(obj->fC0[0]), "j"(scale));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(state->f4C));
    __asm__("vmulx.xyz %0, %1, %2x"
            : "=j"(transform[1]) : "0"(obj->fC0[1]), "j"(scale));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(state->f4C));
    __asm__("vmulx.xyz %0, %1, %2x"
            : "=j"(transform[2]) : "0"(obj->fC0[2]), "j"(scale));
    transform[3] = obj->f10;
    if (state->f44 == 2) {
        color = func_0047ED10(0x30);
    }
    func_L00_005B7820(D_00222B28, transform, 0xE, color, 0xF, 0, 0.0f);
}

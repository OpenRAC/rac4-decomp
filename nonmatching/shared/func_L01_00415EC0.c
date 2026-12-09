/* cflags: -mvu0-use-vf0-vf2 */
/* NTSC-U: SIZE ours 324 / disc 340.
 * The VU subtraction and send guard have a shorter branch layout.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_00415EC0 nonmatching/shared/func_L01_00415EC0.c --diff
 */
#include "vu0.h"

typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s32 fC;
    f32 f10[3];
    f32 f1C[3];
} Type1;

extern u8 D_172160[];
extern s32 D_00220630;
extern s32 D_00212130;
extern s32 func_00511298(void *);
extern s32 func_00547D58(s32, s32);
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);

/* Sends the type-eight position record and marks the object's request state. */
void func_L01_00415EC0(u8 *obj, u8 *other)
{
    Type1 request;
    u8 *state = *(u8 **)(obj + 0xAC);
    u8 *owner = *(u8 **)(state + 0x64);
    vu0_q pos;

    request.f8 = *(s32 *)(D_172160 + 0x218);
    request.f0 = 5;
    request.f3 = 8;
    request.f2 = owner[0x2F10] | 0x40;
    if (state[0x48] == 1) {
        request.f2 |= 0x80;
    }
    request.fC = func_00511298(other);
    request.f4 = func_00547D58(*(s32 *)(owner + 0x26E4), 5);
    pos = *(vu0_q *)(obj + 0x10);
    if (request.fC != D_00220630 && other != NULL) {
        __asm__("vsub.xyz %0, %1, %2"
                : "=j"(pos) : "0"(pos), "j"(*(vu0_q *)(other + 0x10)));
    }
    vec_unpack(request.f1C, pos);
    vec_unpack(request.f10, *(vu0_q *)(state + 0x10));
    if (*(s32 *)(D_172160 + 0x258) == 0) {
        func_01E9E270(D_172160[0x7F8], *(s32 *)(D_172160 + 8),
                     -1, D_00212130, sizeof(request), &request);
    }
    state[0x4B] = 1;
}

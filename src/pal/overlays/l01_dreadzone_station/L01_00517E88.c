/* cflags: -mvu0-use-vf0-vf2 */
/* PAL version of func_L01_00515C50: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"

extern void func_L01_00518060(void *);
extern s32 func_004FDEE8(s32, s32 *, s32 *);
extern void func_0047C138(s32, s32, s32);
extern void func_L01_005D73D0();
extern f32 func_00454328(f32, f32);
extern void func_L00_005F11F8(void *, s32 *, s32 *, f32, f32, f32);
extern u8 *D_L01_003660F8[];
extern s32 D_L01_00220580;

typedef struct {
    s32 f0;
    u8 pad04[0x18];
} Type1;

extern Type1 D_L01_003B6FB8[];

/* Initialize the object state and notify nearby players. */
void func_L01_00517E88(u8 *arg0)
{
    s32 *state = *(s32 **)(arg0 + 0xAC);
    u8 **slot;
    u8 *player;
    s32 count;
    s32 stride;
    s32 mode;
    s32 *f8;
    s32 *fC;
    vu0_q delta[1];

    func_L01_00518060(arg0);
    if (func_004FDEE8(*(s16 *)(arg0 + 0xBC), state, state + 1)) {
        arg0[0x31] = 1;
        *(u16 *)(arg0 + 0x34) &= ~1;
        *(s32 *)(arg0 + 0x98) = *(s32 *)(*(u8 **)(arg0 + 0x24) + 0x10);
        state[0] = 1;
        slot = D_L01_003660F8;
        f8 = state + 2;
        fC = state + 3;
        stride = sizeof(Type1);
        mode = 3;
        player = D_L01_003660F8[0];
        for (count = 9; count >= 0; count--, player = *slot) {
            if (player != 0) {
                vu0_q a = *(vu0_q *)(player + 0xA0);
                vu0_q b = *(vu0_q *)(arg0 + 0x10);
                vu0_q bits;
                s32 index;

                __asm__("vsub.xyz %0, %0, %2\n\t"
                        "vmul.xyzw %0, %0, %0\n\t"
                        "vaddy.x %0, %0, %0y\n\t"
                        "qmfc2.ni %1, %0"
                        : "=j"(delta[0]), "=r"(bits) : "j"(a), "0"(b));
                if (vec_x(bits) < 25.0f) {
                    index = (*(s32 (**)(u8 *))(*(u8 **)(player + 0x14) + 0x4C))(player);
                    func_0047C138(index, 3, 0x3463);
                    index = (*(s32 (**)(u8 *))(*(u8 **)(player + 0x14) + 0x4C))(player);
                    if (*(s32 *)((u8 *)D_L01_003B6FB8 + index * stride) == mode &&
                        (*(u32 *)(*(u8 **)(player + 0x2F00) + 0x1A4) & 0x10)) {
                        D_L01_00220580 = *(s16 *)(arg0 + 0xBC);
                        func_L01_005D73D0(*(void **)(player + 0x2F10), 0x1D);
                    }
                }
            }
            slot++;
        }
        *(f32 *)(arg0 + 0xF8) = func_00454328(*(f32 *)(arg0 + 0xF8), 0.12566371f);
        func_L00_005F11F8(arg0, f8, fC, 0.05f, 0.05235988f, *(f32 *)(state + 4));
    }
}

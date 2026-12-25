/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"

#include "vu0.h"

extern void func_L01_00515E28(void *);
extern s32 func_L00_006941F0(s32, s32 *, s32 *);
extern void func_L00_005F0FC0(s32, s32, s32);
extern void func_L01_005D73D0();
extern f32 func_L00_005BCFE8(f32, f32);
extern void func_L00_0052DB78(void *, s32 *, s32 *, f32, f32, f32);
extern u8 *D_3660F8[];
extern s32 D_002204C8;
typedef struct {
    s32 f0;
    u8 pad04[0x18];
} Type1;
extern Type1 D_003B6F78[];

/* Update of a terminal-like moby: once func_L00_006941F0 accepts it, shows it, turns it, and
   lets a hero within 5 units with button bit 0x10 open screen 0x1D. */
void func_L01_00515C50(u8 *moby)
{
    s32 *pvars = *(s32 **)(moby + 0xAC);
    u8 **hero_entry;
    u8 *hero;
    s32 count;
    s32 stride;
    s32 mode;
    s32 *f8;
    s32 *fC;
    vu0_q delta[1];

    func_L01_00515E28(moby);
    if (func_L00_006941F0(*(s16 *)(moby + 0xBC), pvars, pvars + 1)) {
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= ~1;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        pvars[0] = 1;
        hero_entry = D_3660F8;
        f8 = pvars + 2;
        fC = pvars + 3;
        stride = sizeof(Type1);
        mode = 3;
        hero = D_3660F8[0];
        for (count = 9; count >= 0; count--, hero = *hero_entry) {
            if (hero != 0) {
                vu0_q a = *(vu0_q *)(hero + 0xA0);
                vu0_q b = *(vu0_q *)(moby + 0x10);
                vu0_q bits;
                s32 index;

                __asm__("vsub.xyz %0, %0, %2\n\t"
                        "vmul.xyzw %0, %0, %0\n\t"
                        "vaddy.x %0, %0, %0y\n\t"
                        "qmfc2.ni %1, %0"
                        : "=j"(delta[0]), "=r"(bits) : "j"(a), "0"(b));
                if (vec_x(bits) < 25.0f) {
                    index = (*(s32 (**)(u8 *))(*(u8 **)(hero + 0x14) + 0x4C))(hero);
                    func_L00_005F0FC0(index, 3, 0x3463);
                    index = (*(s32 (**)(u8 *))(*(u8 **)(hero + 0x14) + 0x4C))(hero);
                    if (*(s32 *)((u8 *)D_003B6F78 + index * stride) == mode &&
                        (*(u32 *)(*(u8 **)(hero + 0x2F00) + 0x1A4) & 0x10)) {
                        D_002204C8 = *(s16 *)(moby + 0xBC);
                        func_L01_005D73D0(*(void **)(hero + 0x2F10), 0x1D);
                    }
                }
            }
            hero_entry++;
        }
        *(f32 *)(moby + 0xF8) = func_L00_005BCFE8(*(f32 *)(moby + 0xF8), 0x1.aceea2p-4f);
        func_L00_0052DB78(moby, f8, fC, 0.05f, 0x1.657186p-5f, *(f32 *)(pvars + 4));
    }
}

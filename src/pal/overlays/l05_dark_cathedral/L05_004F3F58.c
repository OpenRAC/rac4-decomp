/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"

extern PalEffectQuad D_00222C50;
extern s64 func_L05_004F4FB0(u8 *);
extern f32 func_00488A58(void *);
extern void func_L00_005E85D0(u8 *, f32, s32, s32, PalEffectQuad);
extern s32 func_L01_005B2560(void *);
extern void func_00477AD0(u8 *, u8 *);
extern s32 func_004E2038(s32, s32, u8 *, s32);
extern void func_L05_004F4230(u8 *);
extern void func_L01_005AC970(u8 *, s32, s32);
extern s32 func_L01_005A5EB0(void *);
extern PalEffectQuad func_00475FC0(PalEffectQuad, PalEffectQuad, f32);

void func_L05_004F3F58(u8 *p)
{
    u8 *s, *other;
    u64 state;

    if (func_L05_004F4FB0(p))
        return;

    s = *(u8 **)(p + 0xAC);
    if (func_00488A58(p) == 0.0f)
        func_L00_005E85D0(p, (f32)*(s32 *)(s + 0x284), *(s32 *)(s + 0x298), 0x800, (PalEffectQuad)0);
    func_L01_005B2560(p);
    func_00477AD0(p, NULL);

    state = *(u32 *)(s + 0x3A0);
    if (state == 0x10001UL)
        func_004E2038(1, 0, p, 0x2125);

    if (*(f32 *)(s + 0x280) <= 0.0f) {
        PalEffectQuad origin = *(PalEffectQuad *)(*(u8 **)(s + 0x450) + 0x10);
        func_0041B550(origin, PAL_COLORED_EFFECT_ARGS(1.0f), D_00222C50);
        func_004E2038(2, 0, p, 0x2125);
        func_L05_004F4230(p);
    } else {
        func_L01_005AC970(p, 5, -1);
        func_L01_005A5EB0(p);
        if (!s[0x47D]) {
            other = *(u8 **)(s + 0x470);
            if (other) {
                *(PalEffectQuad *)(s + 0x440) = *(PalEffectQuad *)(other + 0x440);
                s[0x47D] = 1;
            }
        } else if ((other = *(u8 **)(s + 0x470))) {
            *(PalEffectQuad *)(s + 0x440) = func_00475FC0(
                *(PalEffectQuad *)(other + 0x440), *(PalEffectQuad *)(s + 0x440), 0.88f);
        }
    }
}

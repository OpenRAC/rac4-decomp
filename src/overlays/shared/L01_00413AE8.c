/* cflags: -fno-thread-jumps */
#include "common.h"
/* No donor. Reconstructed from the retail object-effect callback and its two draw sites. */
#define FIELD(o,t,n) (*(t)((u8 *)(o)+(n)))
extern s32 D_0038EB24[],D_0024AEF0[],*D_0021DDA4; extern void *D_00222AA4[];
extern void func_L01_004116F0(void *);
extern void func_004493E8(void *,void (*)(void *),void *);
extern s32 func_L00_006CE468(void *);
extern void func_L01_00539B70(s32, void *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
void func_L01_00413AE8(void *object, void *actor) {
    s32 tick;
    s32 mode;
    void *effect;

    effect = FIELD(object, void **, 0xAC);
    if (FIELD(actor, u8 *, 0x266D) != 0) {
        FIELD(object, s8 *, 0x31) = 0;
        FIELD(object, u16 *, 0x34) = (u16) (FIELD(object, u16 *, 0x34) | 1);
    }
    if ((FIELD(actor, u8 *, 0x266D) != 0) && (D_0038EB24[0] == 0)) {
        void (*cb)(void *)=func_L01_004116F0;
        func_004493E8(D_00222AA4,cb,object);
        mode = *D_0021DDA4;
        if (mode == 1) {
            D_0024AEF0[0] = mode;
        }
    }
    if ((FIELD(actor, u8 *, 0x2660) == 0) && (FIELD(actor, f32 *, 0x1A20) >= 1.0f)) {
        FIELD(effect, u8 *, 0x2C) = 1U;
        FIELD(effect, s32 *, 0x30) = (s32) FIELD(actor, s32 *, 0x19FC);
    } else {
        FIELD(effect, u8 *, 0x2C) = 0U;
        FIELD(effect, s32 *, 0x30) = 0;
    }
    if (!FIELD(actor, s32 *, 0x2E10) && FIELD(effect, u8 *, 0x2C)) {
        tick = FIELD(effect, u16 *, 0x2E) + 1;
        FIELD(effect, u16 *, 0x2E) = (u16) tick;
        if ((s16)tick >= 0x1F) {
            FIELD(effect, u16 *, 0x2E) = 0U;
        }
        if ((FIELD(effect, f32 *, 4) <= 0.0f) && (func_L00_006CE468(actor) != 0) && ((s16) FIELD(effect, u16 *, 0x2E) >= 6) && (FIELD(actor, u8 *, 0x266D) != 0)) {
            func_L01_00539B70(FIELD(FIELD(actor, void **, 0x14), s32 (**)(void *), 0x4C)(actor), object, 0x200000FF, 0, 3, -1, 4, 0.8f, 0.0f, 90.f, 0.5f, 0.5f, 40.f, 40.f);
        }
    } else if (FIELD(actor, u8 *, 0x266D) != 0) {
            func_L01_00539B70(FIELD(FIELD(actor, void **, 0x14), s32 (**)(void *), 0x4C)(actor), object, 0xA0FFFFFF, 0, 3, -1, 4, 0.8f, 0.0f, 90.f, 0.5f, 0.5f, 40.f, 40.f);
        }
}

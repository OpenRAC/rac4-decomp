/* cflags: */
/* C from the PAL source src/pal/game/0045E2D8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct E_001F1480 {
    u16 count;
    u16 pad2;
    u32 unk4;
    u32 unk8;
} E_001F1480;

extern E_001F1480 D_001F1400[];
extern u32 D_0021DA70;

extern s32 func_0045D7B0(s16, s16, s16, s32, f32, f32, f32, f32);

s32 func_0045DAC0(s16 arg0, s16 arg1, u32 arg2, s32 arg3) {
    u32 last;

    last = D_001F1400[arg1].unk4;
    if (last == 0) {
        if (last < D_0021DA70) {
            D_001F1400[arg1].unk4 = D_0021DA70;
        }
        return 0;
    }
    if (arg2 < D_0021DA70 - last) {
        if (last < D_0021DA70) {
            D_001F1400[arg1].unk4 = D_0021DA70;
        }
        return func_0045D7B0(arg0, arg1, arg3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    return 0;
}

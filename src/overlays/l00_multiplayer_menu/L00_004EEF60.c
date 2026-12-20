/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004B3160 (src/levels/39_multiplayer_menu/L39_004B3100.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} S_004B3160;
extern void func_0011A518(void *, s32, s32);
extern s32 func_001269A0(void *);
extern s32 func_00127AD0(s32, s32);
extern void func_001269B0(s32);

s32 func_L00_004EEF60(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    S_004B3160 s;
    s32 r, x;
    func_0011A518(&s, 0, 0x30);
    s.f4 = a0;
    s.f8 = a1;
    s.fC = a2;
    s.f10 = 0;
    s.f14 = a3;
    s.f20 = a5;
    r = func_001269A0(&s);
    if (r <= 0) {
        return r;
    }
    x = func_00127AD0(r, a4);
    if (x < 0) {
        func_001269B0(r);
        return x;
    }
    return r;
}

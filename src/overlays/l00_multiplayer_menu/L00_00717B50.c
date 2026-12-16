/* cflags: -O2 -G0 -mno-split-addresses */
#include "common.h"

extern s32 D_00223240[];
extern s32 D_00223260;
extern s32 D_00223268[];

s32 func_00472560(s32);
void func_0046D668(void);
void func_0046D6A8(s32, s32, s32, s32);
void func_L00_00717CC8(s32, s32, s32, f32, f32, f32);

void func_L00_00717B50(s32 arg0, s32 arg1, f32 f12, f32 f13, f32 f14, s32 arg2, s32 arg3, s32 t0, s32 t1) {
    s32 i;
    D_00223260 = 0;
    for (i = 0; i < 4; i++) {
        D_00223240[i] = -1;
        D_00223268[i] = func_00472560(0x28);
    }
    func_0046D668();
    func_0046D6A8(arg2, arg3, t0, t1);
    func_L00_00717CC8(0, arg0, arg1, f12, f13, f14);
}

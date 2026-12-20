/* cflags: -fno-sched-interblock */
#include "common.h"

extern u8 *D_003660F8[];
extern s32 D_0021DDB8;
extern s32 D_00223D58;
extern char D_00222418[];
extern char D_0039FCC8[];
extern char D_003B33B0[];
extern s32 func_00505AD8(s32);
extern s32 func_0045E038(s32);
extern s32 func_L00_0069D318(s32, u32);
extern void func_L01_005D74F0(s32, s32, s32);
extern s32 func_0011D920(char *destination, const char *format, ...);

/* Updates the active slots with a percentage or a formatted duration. */
void func_L01_004E5898(u8 *arg0) {
    f32 *vars = *(f32 **)(arg0 + 0xAC);
    s32 i;
    s32 m;
    f32 k240 = 240.0f;
    f32 half = 0.5f;
    f32 k100 = 100.0f;

    u8 **pp = D_003660F8;
    u8 *pl = *pp;

    for (i = 0; i < 10; pp++, i++, pl = *pp) {
        if (pl != 0) {
            func_00505AD8(i);
            if ((f32)(D_0021DDB8 % 240) / k240 < half) {
                func_L00_0069D318(0xE0007, func_0045E038(0x3510));
                func_0011D920((char *)&D_00223D58, D_00222418, (s32)(vars[0] * k100));
                func_L00_0069D318(0xE0008, (s32)&D_00223D58);
            } else {
                s32 t = *(s32 *)(*(u8 **)(*(u8 **)((u8 *)vars + 0xC) + 0xAC) + 0xAC);
                func_L01_005D74F0(0, func_0045E038(0x255D), t);
                m = t / 60;
                func_0011D920(D_0039FCC8, D_003B33B0, m / 60, m - m / 60 * 60, (t - m * 60) * 100 / 60);
                func_L00_0069D318(0xE0008, (s32)D_0039FCC8);
            }
        }
    }
}

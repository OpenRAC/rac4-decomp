#include "common.h"

extern void func_0044B110(s32 arg0);
extern void func_0044B128(void);
extern void func_004E7990(s32 command, long value, s32 unused);
extern void func_00501DD0(f32 a, f32 b, f32 c, f32 d);
extern void func_00501DF8(void);
extern void func_0050C2B0(void *a0, void *a1, s32 a2, f32 fparg0);
extern s32 func_0050CE48(char *p, u32 mask);
extern u8 D_00220AC0;
extern s32 D_1DFCF0[];
extern s32 D_20C3F0[];
extern u32 D_221E20;

// Runs the object's draw-phase calls: sets up the small table, then issues the GS packet writes for the two flags.
void func_0050CE70(void *arg0, s32 arg1, s32 arg2, f32 fparg0)
{
    s32 buf[6];
    s32 var_s1;
    s32 *var_s0;
    s32 obj;

    buf[0] = 0;
    buf[1] = 0;
    ((f32 *)buf)[2] = 1.0f;
    ((f32 *)buf)[3] = 1.0f;
    buf[4] = 0;
    buf[5] = 0;
    obj = *(s32 *)((u8 *)arg0 + 8);
    ((void (*)(void *, s32, void *, s32))(*(s32 *)(obj + 0x28)))(arg0, arg1, buf, 1);
    if (func_0050CE48(arg0, 2) != 0) {
        s32 *g = D_1DFCF0;
        func_004E7990(0x4E, 0x31000000 | (g[2] >> 13), 0);
        func_004E7990(0x4C, ((g[1] >> 13) | 0x80000) | ((long)-1 << 32), 0);
        if (D_00220AC0 != 0) {
            ((s32 *)D_221E20)[0] = 0x30000015;
            ((s32 *)D_221E20)[1] = (s32)D_20C3F0;
            ((s32 *)D_221E20)[2] = 0;
            ((s32 *)D_221E20)[3] = 0x50000015;
            D_221E20 += 0x10;
        }
        func_004E7990(0x47, 0x3000D, 0);
        func_0044B110(0xFFFFFF);
    }
    if (func_0050CE48(arg0, 1) != 0) {
        var_s1 = 0;
        func_00501DD0(((f32 *)buf)[0], ((f32 *)buf)[1], ((f32 *)buf)[2], ((f32 *)buf)[3]);
        if (*(s32 *)((u8 *)arg0 + 0x1E8) > 0) {
            var_s0 = (s32 *)((u8 *)arg0 + 0x40);
            do {
                func_0050C2B0((void *)*var_s0, buf, arg2, fparg0);
                var_s1 += 1;
                var_s0 += 1;
            } while (var_s1 < *(s32 *)((u8 *)arg0 + 0x1E8));
        }
        func_00501DF8();
    } else {
        var_s1 = 0;
        if (*(s32 *)((u8 *)arg0 + 0x1E8) > 0) {
            var_s0 = (s32 *)((u8 *)arg0 + 0x40);
            do {
                func_0050C2B0((void *)*var_s0, buf, arg2, fparg0);
                var_s1 += 1;
                var_s0 += 1;
            } while (var_s1 < *(s32 *)((u8 *)arg0 + 0x1E8));
        }
    }
    if (func_0050CE48(arg0, 2) != 0) {
        s32 *g;
        func_0050CE48(arg0, 4);
        g = D_1DFCF0;
        func_004E7990(0x4C, 0x80000 | (g[1] >> 13), 0);
        func_004E7990(0x4E, ((g[2] >> 13) | 0x31000000) | ((long)0x8000 << 17), 0);
        func_004E7990(0x47, 0x7000D, 0);
        func_0044B110(0xFFFFF0);
    }
    if (func_0050CE48(arg0, 8) != 0) {
        func_004E7990(0x47, 0x3000D, 0);
        func_0044B128();
    }
}

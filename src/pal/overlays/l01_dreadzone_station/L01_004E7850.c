/* cflags: -fno-sched-interblock */
#include "common.h"

extern u8 *D_003660F8[10];
extern s32 D_0021DE40;
extern s32 D_00223E58;
extern char D_002224C8[];
extern char D_0039FCC8[];
extern char D_003B33F0[];
extern void func_00505AD8(s32);
extern const char *func_0045E850(s32 id);
extern s32 func_L00_006A0AF8(s32, const char *);
extern void func_L01_005DBFA0(s32 a0, const char *a1, s32 a2);
extern s32 func_0011D920(char *destination, const char *format, ...);

void func_L01_004E7850(u8 *arg0) {
    f32 *vars = *(f32 **)(arg0 + 0xAC);
    s32 i;
    s32 m;
    s32 r;
    f32 k200 = 200.0f;
    f32 half = 0.5f;
    f32 k100 = 100.0f;

    u8 **pp = D_003660F8;
    u8 *pl = *pp;

    for (i = 0; i < 10; pp++, i++, pl = *pp) {
        if (pl != 0) {
        func_00505AD8(i);
        m = D_0021DE40;
        r = m % 200;
        if ((f32)r / k200 < half) {
            func_L00_006A0AF8(0xE0007, func_0045E850(0x3510));
            func_0011D920((char *)&D_00223E58, D_002224C8, (s32)(vars[0] * k100));
            func_L00_006A0AF8(0xE0008, (char *)&D_00223E58);
        } else {
            s32 t = *(s32 *)(*(u8 **)(*(u8 **)((u8 *)vars + 0xC) + 0xAC) + 0xAC);
            func_L01_005DBFA0(0, func_0045E850(0x255D), t);
            m = t / 50;
            func_0011D920(D_0039FCC8, D_003B33F0, m / 60, m - m / 60 * 60, (t - m * 50) * 2);
            func_L00_006A0AF8(0xE0008, D_0039FCC8);
        }
        }
    }
}

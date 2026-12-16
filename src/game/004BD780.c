/* cflags: @divpad -ffast-math */
#include "common.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
extern s32 func_0044B080(f32);
extern s32 func_004534D0(s32 *);
extern s32 func_004A1730(void *);
extern void func_004BD8E0(void);
extern void func_004BE068(void);
extern void func_004BE878(void);
extern void func_004BFB88(void);
extern void func_004C1068(void);
extern void func_005014B0(s32 *a0);
extern s32 func_00505410(u32 id, f32 amount);
extern s32 func_00505B20(void);
extern s32 D_00221860;
extern u8 D_0030B358[];

/* Per-slot update: advances the state at +0, then runs the handlers selected by the flag bits at +4. */
void func_004BD780(s32 *arg0) {
    s32 *p = (s32 *)(D_0030B358 + func_00505B20() * 0x258);

    switch (p[0]) {
    case 1:
        func_004BD8E0();
        func_004BE068();
        break;
    case 0:
        p[0] = 1;
        break;
    case 2:
        if (func_004534D0(p + 3) != 0) {
            func_005014B0(arg0);
        } else {
            f32 t;
            f32 ten;
            func_0044B080(0.1f);
            ten = 10.0f;
            t = (f32)p[3] - 20.0f;
            t = t / ten;
            func_00505410(D_00221860, MAX(MIN(t, 1.0f), 0.0f));
        }
        break;
    }
    if (p[1] & 2) {
        func_004BE878();
    }
    if (p[1] & 4) {
        func_004BFB88();
    }
    func_004A1730(p + 0x7B);
    if (p[1] & 1) {
        func_004C1068();
    }
}

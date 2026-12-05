/* cflags: -G0 */
#include "common.h"

extern s32 func_L00_005C9F50(s32);
extern void func_L00_0071ADF0(void *arg0, u32 arg1, s32 arg2, char *arg3);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern void *func_L00_0071AEF0(void *arg0);
extern void func_L00_0071AFE8(void *, void *);
extern u8 D_004BE7D0[];

typedef struct Type1 {
    char _p0[0x58];
    void *f58;
    char _p1[0x238 - 0x5C];
    u32 f238;
    s32 f23C;
    s32 f240;
    char _p2[0x24C - 0x244];
    void *f24C;
    char _p3[0x260 - 0x250];
    u8 f260;
} Type1;

// Build the list records on the stack, hand them to the setup routine, and return the object.
void *func_L00_00749FB8(void *arg0) {
    Type1 *obj = arg0;
    s32 w[0x1B4];
    s32 neg;
    s32 *rec_a;
    s32 *rec_b;
    s32 *rec_c;
    s32 *rec_d;
    s32 *rec_e;
    s32 *rec_f;
    s32 *rec_g;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 a3;
    s32 a4;
    s32 a5;
    s32 t0;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 t4;
    s32 t5;

    neg = -1;
    func_L00_0071AEF0(obj);
    obj->f58 = D_004BE7D0;
    obj->f238 = 0xFFFFFFFF;
    obj->f23C = 0x18;
    obj->f240 = 0x49000000;
    obj->f24C = (u8 *)obj + 0x264;
    w[0] = neg;
    func_L00_0071ADF0(w, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(w, 0xFFFFFFFF, 0, 0, 0x49000010, 0);

    a0 = obj->f240 | 0x10;
    t0 = func_L00_005C9F50(0xF56);
    rec_a = w + 0x110 / 4;
    rec_a[0] = neg;
    func_L00_0071ADF0(rec_a, 5, a0, t0);
    rec_a[0] = 0;

    a1 = obj->f240 | 0xF;
    t1 = func_L00_005C9F50(0xF58);
    rec_b = w + 0x150 / 4;
    rec_b[0] = neg;
    func_L00_0071ADF0(rec_b, 4, a1, t1);
    rec_b[0] = 0;

    a2 = obj->f240 | 0xE;
    t2 = func_L00_005C9F50(0x18CC);
    rec_c = w + 0x190 / 4;
    rec_c[0] = neg;
    func_L00_0071ADF0(rec_c, 3, a2, t2);
    rec_c[0] = 0;

    a3 = obj->f240 | 0x11;
    t3 = func_L00_005C9F50(0x12C2);
    rec_d = w + 0x1D0 / 4;
    rec_d[0] = neg;
    func_L00_0071ADF0(rec_d, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(rec_d, 0xFFFFFFFF, 0, 0, a3, t3);

    a4 = obj->f240 | 0xD;
    t4 = func_L00_005C9F50(0x23C6);
    rec_e = w + 0x2E0 / 4;
    rec_e[0] = neg;
    func_L00_0071ADF0(rec_e, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(rec_e, 0xFFFFFFFF, 0, 0, a4, t4);

    a5 = obj->f240 | 0xC;
    t5 = func_L00_005C9F50(0x23C1);
    rec_f = w + 0x3F0 / 4;
    rec_f[0] = neg;
    func_L00_0071ADF0(rec_f, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(rec_f, 0xFFFFFFFF, 0, 0, a5, t5);

    rec_g = w + 0x500 / 4;
    rec_g[0] = neg;
    func_L00_0071ADF0(rec_g, 0xFFFFFFFF, 0, 0);
    rec_g[0x40 / 4] = neg;

    w[0x54C / 4] = (s32)rec_a;
    w[0x548 / 4] = (s32)w;
    w[0x550 / 4] = (s32)rec_b;
    w[0x554 / 4] = (s32)rec_c;
    w[0x558 / 4] = (s32)rec_d;
    w[0x55C / 4] = (s32)rec_e;
    w[0x560 / 4] = (s32)rec_f;
    w[0x544 / 4] = 7;
    func_L00_0071AFE8(obj, rec_g);
    obj->f260 = 0;
    return arg0;
}

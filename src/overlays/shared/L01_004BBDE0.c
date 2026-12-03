#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 f0[0x3C];
    void *f3C;
} Type1;

typedef struct {
    u8 f0[8];
    f32 f8;
    u8 fC[0x18];
} Type2;

extern void func_00591C70(void *object, s32 arg1);
extern s32 func_L00_005BC9B8(void *);
extern s32 func_L00_005E8F08(void *o, s32 a, s32 b);
extern void func_L00_005EB528(void *object, s32 a1, s32 a2, s32 a3);
extern void func_L00_005F15B8(s32 arg0);
extern void func_L00_005F83B0(void *object, f32 *out, void *other);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L01_005A1B38(void *p);
extern Type2 D_003BD3C8[];
extern Type1 D_2423C0[];
extern s32 D_0021DF64;

/* Per-frame update of a linked object: clears its flags, resolves its target and steps its float timer. */
s32 func_L01_004BBDE0(u8 *o) {
    u8 *s1;
    u8 *p;
    u128 q;
    f32 f;
    s32 r;
    s32 i;

    s1 = *(u8 **)(o + 0xAC);
    s1[0x282] = 0;
    if (o[0x20] == 9 || o[0x20] == 7 || o[0x20] == 4) {
        return 0;
    }
    s1[0x2C6] = 0;
    func_L00_005BC9B8(s1 + 0x11A);
    if (o[0x2C] == 0xFF || (D_2423C0 + o[0x2C])->f3C != o) {
        r = 0;
    } else {
        r = func_L00_005E8F08(o, 0x0FFFFFFF, 0);
    }
    f = 0.0f;
    func_L00_005F83B0(o, &f, (void *)r);
    if (0.0f < f) {
        if (o[0x67] != 0) {
            func_L00_005EB528(o, 1, 0, 0);
            *(f32 *)(s1 + 0xF0) = *(f32 *)(s1 + 0xF0) - f * D_003BD3C8[D_0021DF64].f8;
            if (o[0x67] == 3) {
                func_00591C70(o, 5);
            }
            if (*(f32 *)(s1 + 0xF0) <= 0.0f) {
                func_L01_00591BD8(o, 4, -1);
            } else {
                func_L00_0066D220(4, 0, o);
            }
        }
    }
    o[0x2C] = 0xFF;
    func_L00_005F15B8((s32)o);
    func_L01_005A1B38(o);
    if (o[0x67] == 5) {
        return 0;
    }
    if (*(s32 *)(s1 + 0x60) != 0) {
        q = *(u128 *)(s1 + 0x50);
        s1[0x2C6] = 1;
        *(u128 *)(s1 + 0x2E0) = q;
    } else {
        i = *(s32 *)(s1 + 0x74);
        if (i < 0) {
            return 0;
        }
        p = *(u8 **)(s1 + (i << 2) + 0xA0);
        if (p == 0) {
            return 0;
        }
        q = *(u128 *)(p + 0x10);
        s1[0x2C6] = 1;
        *(u128 *)(s1 + 0x2E0) = q;
    }
    return 0;
}

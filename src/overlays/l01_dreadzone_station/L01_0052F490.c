#include "common.h"

typedef int Type1 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    Type1 f10;
    u8 pad20[3];
    u8 f23;
    u8 pad24[0xD];
    u8 f31;
    u8 pad32[2];
    u16 f34;
} Type2;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0x178];
    Type2 *f1F0;
} Type3;

extern Type3 D_23F600[];
extern f32 D_222A60;
s32 D_21E284 = 0;
extern void func_0052D4F0(Type1, f32);
extern void func_0052D660(Type1, f32);
extern s32 func_L00_005BC980(void *p);

/* Update the object's flags and emit effects while the countdown is active. */
void func_L01_0052F490(void)
{
    Type2 *obj = D_23F600[0].f1F0;
    s32 i;

    obj->f34 |= 0x2000;
    if (D_23F600[0].f74 == 320) {
        D_21E284 = 60;
    }
    if (D_222A60 >= 0.0f) {
        D_222A60 -= 0.05f;
    }
    if (D_21E284 == 0) {
        Type2 *current = D_23F600[0].f1F0;
        if (current->f23 != 127) {
            current->f23 += 4;
        }
    }
    if (D_21E284 > 0) {
        D_23F600[0].f1F0->f31 = 0;
        D_23F600[0].f1F0->f23 = 0;
        if (D_23F600[0].f74 % 10 == 0) {
            for (i = 199; i >= 0; i--) {
                func_0052D4F0(D_23F600[0].f1F0->f10, 1.0f);
            }
        }
        for (i = 0; (f32)i < (f32)((90 - D_21E284) / 8) * 0.5f; i++) {
            func_0052D660(D_23F600[0].f1F0->f10, 1.0f);
        }
        if (func_L00_005BC980(&D_21E284)) {
            D_222A60 = 0.6f;
            D_23F600[0].f1F0->f31 = 1;
            D_23F600[0].f1F0->f23 = 3;
        }
    }
}

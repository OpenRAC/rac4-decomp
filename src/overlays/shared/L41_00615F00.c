#include "common.h"

typedef struct {
    u32 f0;
    u8 pad4[0x2669];
    u8 f266D;
    u8 pad266E[0x88A];
    void *f2EF8;
    u8 pad2EFC[0x1C];
    s32 f2F18;
} Type1;

typedef struct {
    u8 pad0[0x67];
    u8 f67;
} Type2;

typedef struct {
    u8 pad0[0x2B0];
    Type2 *f2B0;
    u8 pad2B4[0x34];
    f32 f2E8;
    u8 pad2EC[0x18];
    s32 f304;
    u8 pad308[0x38];
} Type3;

typedef struct {
    u8 pad0[0x254];
    s32 f254;
} Type4;

extern void func_L00_006EF5C0(void *, u32, s32, s32);
extern s32 *D_0021DDA4;
extern u8 D_172160[];
extern Type1 *D_344C38[];
extern Type3 D_359E60[];
s32 D_002206C4 = 0;

/* Sends a message for each entry of D_344C38 that is in state 2 or 3, then for each expired entry of D_359E60. */
void func_L41_00615F00(void) {
    Type1 *p;
    Type1 *q;
    Type3 *e;
    s32 i;
    s32 r;
    u8 t;

    for (i = 0; i < *D_0021DDA4; i++) {
        p = D_344C38[i];
        if (p != 0 && p->f266D != 0) {
            r = 0;
            switch (p->f2F18) {
            case 1:
            case 4:
                r = 0;
                break;
            case 2:
            case 3:
                r = 1;
                break;
            }
            if (r != 0) {
                q = D_344C38[i];
                if (q->f2EF8 != 0) {
                    func_L00_006EF5C0(q->f2EF8, q->f0, r, ((Type4 *)D_172160)->f254);
                } else {
                    q->f2F18 = 0;
                }
            }
        }
    }
    for (i = 0; i < D_002206C4; i++) {
        e = &D_359E60[i];
        if (e != 0 && e->f2B0 != 0 && e->f2E8 <= 0.0f) {
            t = e->f2B0->f67;
            if (t != 7 && t != 9 && t != 11 && t != 10) {
                e->f304 = 0;
                func_L00_006EF5C0(e, 0xFFFFFFFF, 6, ((Type4 *)D_172160)->f254);
            }
        }
    }
}

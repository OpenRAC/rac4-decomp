#include "common.h"

typedef struct Type1 Type1;

struct Type1 {
    u8 pad0[0xBC];
    s16 fBC;
};

typedef struct {
    u8 pad0[0x3C];
    s32 f3C;
    s32 f40;
} Type2;

typedef struct {
    Type2 *(*f0)(Type1 *);
} Type3;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[2];
    s16 f16;
    u8 pad18[0x30];
    f32 f48;
    f32 f4C;
} Type4;

extern void *func_0046D428(s32 object_class, s32 selector, s32 unused);
extern s32 func_00472818(void *p);
extern f32 func_L01_005A21A8(Type1 *owner, s32 id);
extern s32 D_00222E14;
/* Keep the retail gp-relative load. The strong definition is in src/pal/overlays/shared/L01_004DB850.c. */
s32 D_00222E60 __attribute__((weak)) = 0;
extern u16 *D_0028C0E0[];

/* Returns 0 when the object +0x3C or an object of the D_0028C0E0 id list fails func_00472818, else whether func_L01_005A21A8 exceeds the +0x4C (f16 == 2) or +0x48 limit. */
s32 func_L01_005A72B8(Type1 *self, Type4 *arg1)
{
    Type3 *cb;
    Type2 *e;
    u16 *ent;
    s32 obj;
    f32 d;
    s32 r;

    cb = (Type3 *)func_0046D428(self->fBC, 0xE, 0x1C);
    if (cb != NULL && cb->f0 != NULL) {
        e = cb->f0(self);
        if (e != NULL) {
            if (e->f3C != -1 && func_00472818((void *)(D_00222E14 + (e->f3C << 8))) == 0) {
                return 0;
            }
            if (e->f40 != -1) {
                ent = D_0028C0E0[e->f40];
                while ((e->f40 & 0xFF) != 0xFF && e->f40 <= D_00222E60 && ent != NULL) {
                    if ((s16)ent[-1] < 0 && ent != D_0028C0E0[e->f40]) {
                        break;
                    }
                    obj = D_00222E14 + ((*ent & 0x7FFF) << 8);
                    if (obj == 0) {
                        break;
                    }
                    if (func_00472818((void *)obj) == 0) {
                        return 0;
                    }
                    ent++;
                }
            }
        }
    }
    d = func_L01_005A21A8(self, arg1->f10);
    if (arg1->f16 == 2 ? arg1->f4C < d : arg1->f48 < d) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

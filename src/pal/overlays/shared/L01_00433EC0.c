#include "common.h"

typedef struct Type2 {
    u16 f0;
    s16 f2;
    u8 f4;
    u8 _p5;
    u8 f6;
    u8 _p7[0x9];
    s32 f10;
    u8 _p14[0x2C];
    u8 f40[1];
} Type2;

typedef struct Type1 {
    u8 _p0[0x20];
    u8 f20;
    u8 _p21[0x8B];
    Type2 *fAC;
    u8 _pB0[0xE];
    u8 fBE;
} Type1;

extern s32 D_00222C28;
extern s32 D_00222B9C;

extern s32 func_L01_004340D0(u8 *moby, u8 *p, s32 arg2);
extern void func_00473A88(void *o, u8 state, s32 type);
extern void func_L01_0055B6A8(s32 arg0, u8 *list, s32 reverse);
extern s32 func_00453D20(s16 *);
extern void func_L01_00558B80(void *context, u8 *state, s32 propagate);
extern void func_L01_00433E50(void *arg0);
extern void func_00452FB8(s32 arg0, void *state, s32 arg2);
extern s32 func_L01_0055B760(void *, const void *);
extern void func_004493E8(void *, void (*)(void *), void *);
extern void func_0046BDD0(void *);
extern void func_L01_00434608(void *object);


/* Per-frame state machine of an object driven by its state byte f20. */
void func_L01_00433EC0(Type1 *o) {
    Type2 *s = o->fAC;
    u8 v;

    switch (o->f20) {
    case 0:
        v = s->f4;
        v = v < 8 ? v : 7;
        s->f4 = v > 1 ? v : 1;
        func_L01_004340D0((u8 *)o, (u8 *)s, 0);
        return;
    case 2:
        if (!(o->fBE & 4)) {
            return;
        }
        func_00473A88(o, 1, -1);
    case 1:
        func_L01_0055B6A8((s32)&D_00222C28, s->f40, 0);
        s->f2 = s->f0;
        func_00473A88(o, 3, -1);
    case 3:
        if (s->f2 != 0 && func_00453D20(&s->f2)) {
            o->fBE &= ~4;
        }
        if (!(o->fBE & 4)) {
            func_L01_00558B80(&D_00222C28, s->f40, 0);
            func_00473A88(o, 4, -1);
        }
        func_L01_00433E50(o);
        func_00452FB8((s32)&D_00222C28, s->f40, s->f10);
        func_004493E8(&D_00222B9C, func_L01_00434608, o);
        return;
    case 4:
        if (o->fBE & 4) {
            func_L01_0055B6A8((s32)&D_00222C28, s->f40, 0);
            s->f2 = s->f0;
            func_00473A88(o, 3, -1);
        }
        func_L01_00433E50(o);
        func_00452FB8((s32)&D_00222C28, s->f40, s->f10);
        if (func_L01_0055B760(&D_00222C28, s->f40)) {
            func_004493E8(&D_00222B9C, func_L01_00434608, o);
            return;
        }
        if (s->f6) {
            func_0046BDD0(o);
        } else {
            func_00473A88(o, 2, -1);
        }
        return;
    }
}

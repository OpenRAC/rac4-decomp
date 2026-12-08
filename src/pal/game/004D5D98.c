#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    Type1 *f8;
} Type2;

typedef struct {
    char _p0[0x54];
    s32 f54;
} Type3;

extern const char *func_0045E850(s32);
extern void func_00498618(char *buf, s32 value, s32 show_plus);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00506000(s32 handle, s32 enabled);
extern s32 func_005062D0(u32 id, const char *text);
extern s32 func_005063C0(s32 handle, u32 value);
extern s32 func_00506590(s32 handle, u32 value);
/* Keep the retail gp-relative loads. The strong definitions are in src/pal/game/004D6590.c. */
s32 D_0021FC5C __attribute__((weak)) = 0;
s32 D_0021FC58 __attribute__((weak)) = 0;
extern char D_0031B9C4[];

// Enables element 6 or 2 by s->f0, then sets the text of 7 (f0 == 0) or the texts and colours of 3, 4 and 5.
void func_004D5D98(Type3 *arg0, Type2 *arg1, s32 arg2) {
    Type1 *s;
    char *buf;

    s = arg1->f8;
    func_00506000(func_004A1A60(&arg1->f4, 6), s->f0 == 0);
    func_00506000(func_004A1A60(&arg1->f4, 2), s->f0 != 0);
    if (s->f0 == 0) {
        func_005062D0(func_004A1A60(&arg1->f4, 7), func_0045E850(s->f14));
        return;
    }
    func_00506590(func_004A1A60(&arg1->f4, 4), 0x7534);
    func_005062D0(func_004A1A60(&arg1->f4, 3), func_0045E850(s->f14));
    if (s->f8 == 0) {
        func_005062D0(func_004A1A60(&arg1->f4, 5), func_0045E850(0x30DC));
    } else {
        buf = D_0031B9C4 + arg2 * 16;
        func_00498618(buf, s->f8, 0);
        func_005062D0(func_004A1A60(&arg1->f4, 5), buf);
    }
    if (s->f20 != 0) {
        func_005063C0(func_004A1A60(&arg1->f4, 4), 0x80808080);
        func_005063C0(func_004A1A60(&arg1->f4, 3), 0x80808080);
        if (s->f8 == 0) {
            func_005063C0(func_004A1A60(&arg1->f4, 5), 0x8040D0D0);
        } else {
            func_005063C0(func_004A1A60(&arg1->f4, 5), 0x80D0D0D0);
        }
    } else {
        func_005063C0(func_004A1A60(&arg1->f4, 4), 0x80404040);
        func_005063C0(func_004A1A60(&arg1->f4, 3), 0x80404040);
        func_005063C0(func_004A1A60(&arg1->f4, 5), 0x80404080);
    }
    if (arg0->f54 == arg2) {
        func_005063C0(func_004A1A60(&arg1->f4, 4), 0x80D0D0D0);
        func_005063C0(func_004A1A60(&arg1->f4, 3), 0x80D0D0D0);
    }
    switch (s->f0) {
    case 11:
        if (s->f4 == D_0021FC5C) {
            func_005063C0(func_004A1A60(&arg1->f4, 4), 0x8040D0D0);
            func_005063C0(func_004A1A60(&arg1->f4, 3), 0x8040D0D0);
        }
        break;
    case 10:
        if (s->f4 == D_0021FC58) {
            func_005063C0(func_004A1A60(&arg1->f4, 4), 0x8040D0D0);
            func_005063C0(func_004A1A60(&arg1->f4, 3), 0x8040D0D0);
        }
        break;
    }
}

#include "common.h"

extern void func_004700B0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_004700C8(void *arg0, s32 *r, s32 *g, s32 *b);
extern void *func_00476F50(void *);

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    union {
        s32 w;
        u8 b[4];
    } f8;
} Type1;

// Updates an object's color tint state and saves or restores its original RGB color.
void func_00476F88(void *arg0, s32 arg1, s32 arg2, Type1 *arg3) {
    s32 r;
    s32 g;
    s32 b;

    if (arg3 == 0) {
        arg3 = (Type1 *)func_00476F50(arg0);
        if (arg3 == 0) {
            return;
        }
    }
    if (arg1 == arg3->f2 && (arg2 == arg3->f4 || arg3->f0 < 0x14)) {
        return;
    }
    if (arg2 == 0) {
        if (arg1 == 1) {
            arg2 = (s32)0x800000F0;
        } else if (arg1 == 2) {
            arg2 = (s32)0x80F00000;
        } else if (arg1 == 3) {
            arg2 = (s32)0x8010A0A0;
        } else if (arg1 == 4) {
            arg2 = (s32)0x80F0F0F0;
        } else if (arg1 == 5) {
            arg2 = (s32)0x80804000;
        } else if (arg1 == 6) {
            arg2 = (s32)0x80808080;
        } else if (arg1 == 0) {
            arg2 = arg3->f8.w;
        }
    }
    if (arg1 == 0 && arg3->f2 != 0) {
        b = arg3->f8.b[2];
        g = arg3->f8.b[1];
        r = arg3->f8.b[0];
        func_004700B0(arg0, r, g, b);
    } else if (arg3->f2 == 0) {
        func_004700C8(arg0, &r, &g, &b);
        arg3->f8.w = ((*(u8 *)((u8 *)arg0 + 0x23)) << 24) | (b << 16) | (g << 8) | r;
    }
    arg3->f4 = arg2;
    arg3->f2 = arg1;
    arg3->f0 = 0;
}

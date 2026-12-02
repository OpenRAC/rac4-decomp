#include "common.h"

typedef struct Type3 {
    u8 pad0[0x1C];
    void (*f1C)(void *);
    void (*f20)(void *, s32, s32);
    u8 pad24[0x3C - 0x24];
    void (*f3C)(void *, s32);
    u8 pad40[0x4C - 0x40];
    void (*f4C)(void *, s32);
} Type3;

typedef struct Type2 {
    s32 f0;
    s32 f4;
    u8 pad8[0x58 - 0x8];
    Type3 *f58;
} Type2;

typedef struct Type1 {
    s32 f0;
    s32 f4;
    u8 pad8[0x14 - 0x8];
    s32 f14;
    u8 f18;
    u8 pad19[0x5C - 0x19];
    s32 f5C;
    u8 pad60[0xA0 - 0x60];
    s32 fA0[16];
    s32 fE0[16];
    s32 f120;
    Type2 *f124[256];
    s32 f524;
    s32 f528;
    s32 f52C;
} Type1;

extern void func_0069D318(s32, void *);
extern s32 func_0069D408(s32, s32);
extern s32 func_L00_0069D028(s32, s32);
extern void func_L00_00712E78(void *obj);

/* Redraw the entries of the list at p: a colour from the mode, then each entry's method. */
void func_L00_00712F08(Type1 *p) {
    u32 col;
    s32 i;
    s32 j;
    s32 idx;
    s32 s5;

    if (p->f4 != 0) {
        func_L00_00712E78(p);
        if (p->f4 == 3) {
            col = 0x80808080;
        } else if (p->f4 == 4) {
            col = 0x80D6CBBE;
        } else if (p->f4 == 5) {
            col = 0x66A6BEFA;
        } else {
            col = 0x80D6CBBE;
            if (p->f4 == 6) {
                col = 0x66A6BEFA;
            }
        }
        if (p->f14 != 0) {
            if (p->f18 != 0 && p->f4 != 1) {
                func_L00_0069D028(p->f14, 1);
                func_0069D318(p->f14, &p->f18);
                func_0069D408(p->f14, col);
            } else {
                func_L00_0069D028(p->f14, 0);
            }
        }
        if (p->f120 == 0) {
            for (i = 0; i < p->f5C; i++) {
                func_L00_0069D028(p->fA0[i], 0);
                func_L00_0069D028(p->fE0[i], 0);
            }
        } else {
            for (j = 0; j < p->f5C; j++) {
                idx = p->f52C + j;
                if (idx < p->f120) {
                    s5 = p->f124[idx]->f4 == 3;
                    if (s5 == 0) {
                        if (p->f4 == 3) {
                            p->f124[idx]->f58->f20(p->f124[idx], 3, 0);
                        } else if (p->f4 == 5 && idx == p->f524) {
                            p->f124[idx]->f58->f20(p->f124[idx], 5, 0);
                        } else {
                            p->f124[idx]->f58->f20(p->f124[idx], 2, 0);
                        }
                    }
                    p->f124[idx]->f58->f3C(p->f124[idx], p->fA0[j]);
                    p->f124[idx]->f58->f4C(p->f124[idx], p->fE0[j]);
                    p->f124[idx]->f58->f1C(p->f124[idx]);
                    if (s5 == 0) {
                        p->f124[idx]->f58->f20(p->f124[idx], 0, 0);
                    }
                } else {
                    func_L00_0069D028(p->fA0[j], 0);
                    func_L00_0069D028(p->fE0[j], 0);
                }
            }
        }
    }
}

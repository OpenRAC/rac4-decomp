/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 pad00[0x3AD8];
    u8 f3AD8[0x2038];
    s32 f5B10;
} Unk1EE8220;

extern u8 D_0019B460[];
extern u8 D_0019B500[];
extern u8 D_0019B508[];

extern void func_01F0C090(void *, s32);
extern u8 *func_01F07640(s32);
extern s32 func_0011AB04(u8 *);
extern void func_01EEDCD0(u8 *, u8 *, s32);
extern s32 func_01EE8090(Unk1EE8220 *, u8 *);
extern s32 func_0011AFC8(u8 *, u8 *, s32);
extern void *func_0011A518(u8 *, s32, s32);
extern u8 *func_01EF09DC(void *);
extern s32 func_01EE67DC(Unk1EE8220 *, u8 *, u8 *);
extern u8 *func_00122160(u8 *, u8 *);
extern void func_01F07648(s32, u8 *);

void func_01EE8220(Unk1EE8220 *a0, s32 a1) {
    s8 sp0[0x110];
    u8 sp110[0x110];
    u8 *s0;

    if (a1 == 0) {
        func_01F0C090(D_0019B460, 0x78C);
    }

    s0 = func_01F07640(a1);
    func_01EEDCD0(sp0, s0, func_0011AB04(func_01F07640(a1)) + 1);

    if (func_01EE8090(a0, sp0) != 0) {
        func_0011AFC8(sp110, sp0, 0x101);
    } else if (sp0[0] != '/') {
        func_0011A518(sp110, 0, 0x101);
        func_0011AFC8(sp110, func_01EF09DC(&a0->f3AD8), 0x101);
        if (func_01EE67DC(a0, sp110, sp0) == 0) {
            func_01F0C090(D_0019B460, 0x7A1);
            return;
        }
    } else {
        func_0011A518(sp110, 0, sizeof(sp110) - 0xF);
        func_0011AFC8(sp110, func_01EF09DC(&a0->f3AD8), sizeof(sp110) - 0xF);
        s0 = func_00122160(func_00122160(sp110, D_0019B500) + 2, D_0019B508);
        if (s0 == NULL) {
            func_01F0C090(D_0019B460, 0x7AD);
        }
        func_0011AFC8(s0, sp0, func_0011AB04(sp0));
    }

    if (a0->f5B10 != 1) {
        func_01F0C090(D_0019B460, 0x7B3);
    }
    func_01F07648(a1, sp110);
}

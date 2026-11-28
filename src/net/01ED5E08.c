/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8[0x9C];
    void (*unkA4)(void);
    u8 unkA8[0xC];
    s32 unkB4;
    u8 unkB8[4];
    s32 unkBC;
    u8 unkC0[0x14];
    u8 unkD4[0x70];
    u8 unk144[0x10];
    s32 unk154;
    s32 unk158;
    u8 unk15C[0x14];
    u8 unk170[8];
    s32 unk178;
} Stack;

typedef struct {
    u8 pad0[0x9C];
    u8 buf9C[0x70];
    s32 unk10C;
    s32 unk110;
    s32 unk114;
    s32 unk118;
} Arg0;

extern s32 D_00169CD0[];
extern s32 D_00169CD4[];
extern s32 D_00169D30[];
extern s32 func_0011A370(u8 *, u8 *, s32);
extern s32 func_01E9E360(void *, void *);
extern void func_01EA2750(void *);
extern void func_01ED5A90(void);
extern void func_01ED5B20(s32, s32);
extern void func_01ED5B58(s32, s32);

s32 func_01ED5E08(Arg0 *arg0, s32 *arg1, s32 arg2)
{
    Stack sp;
    s32 r;

    if (arg0->unk110 == 0) {
        return 0x17;
    }
    if (D_00169CD0[0] != 1) {
        arg1[0] = 0;
        arg1[1] = -0xF;
        return -0xF;
    }
    if (D_00169CD4[0] != 0) {
        arg1[0] = 0;
        arg1[1] = -0x11;
        return -0x11;
    }
    func_01EA2750(&sp);
    func_0011A370(sp.unk8, (u8 *)arg0, 0x9C);
    sp.unk4 = arg0->unk10C;
    if (arg0->unk110 != 0) {
        func_01ED5B20(arg0->unk110, arg2);
        sp.unkA4 = func_01ED5A90;
    } else {
        func_01ED5B20(0, 0);
    }
    sp.unkB4 = arg0->unk114;
    sp.unkBC = arg0->unk118;
    func_0011A370(sp.unkD4, arg0->buf9C, 0x70);
    sp.unk158 = 0;
    sp.unk154 = 0;
    r = func_01E9E360(&sp, sp.unk170);
    if (r != 0) {
        D_00169D30[0] = r;
        arg1[0] = sp.unk178;
        arg1[1] = -2;
        func_01ED5B58(-2, r);
        return -2;
    }
    arg1[1] = 0;
    arg1[0] = sp.unk178;
    return r;
}

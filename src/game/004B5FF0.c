#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 (*f8)(s32);
} Type3;

typedef struct {
    s32 f00;
    u8 pad04[0x10];
    u8 f14[0x40];
    u8 f54[0x40];
    u8 f94[0x40];
    u8 fD4[0x40];
    u8 f114[0x40];
    u8 f154[0xA4];
} MenuState;

typedef struct {
    u8 pad0[0x1C5];
    u8 f1C5;
    u8 pad1C6[0x304 - 0x1C6];
} PlanetInfo;

extern MenuState D_003098F0[];
extern s32 D_0021EDD4;
extern s32 *D_0021DDA4;
extern s32 D_0021DE10;
extern u8 D_001F87F0[];
u8 D_0021F7E8 = 1;

extern s32 func_0045E038(s32);
extern Type3 *func_0046D428(s32, s32, s32);
extern void func_004A01F0(s32, s32);
extern void func_004B59B8(s32);
extern void func_004B5A60(s32);
extern void func_004B5B20(s32);
extern void func_004B5BE0(s32);
extern void func_004B5CA0(s32);
extern void func_004B5D68(s32);
extern void func_004B5DF8(s32);
extern void func_004B5E18(s32, void *, void *, s32);
extern void func_004B5E70(s32, void *, s32);
extern s32 func_00498D10(void);
extern void func_00498D08(void);
extern void func_00497980(s32);

extern void func_004B6B50(void);
extern void func_004B6D00(void);
extern void func_004B6D58(void);
extern void func_004B6E00(void);
extern void func_004B6E58(void);
extern void func_004B6EB0(void);
extern void func_004B6F10(void);
extern void func_004B6F70(void);
extern void func_004B76C0(void);
extern void func_004B7750(void);
extern void func_004B77F0(void);
extern void func_004B7890(void);
extern void func_004B7968(void);
extern void func_004B79F8(void);
extern void func_004B7B58(void);

void func_004B5FF0(s32 arg0) {
    MenuState *s = &D_003098F0[arg0];

    func_004A01F0(arg0, s->f00);
    func_004B5DF8(arg0);
    if (D_0021EDD4 == 1) {
        func_004B5E18(arg0, s->f14, func_004B76C0, 1);
        func_004B5E18(arg0, s->f54, func_004B7750, 1);
        func_004B5E18(arg0, s->f94, func_004B77F0, 1);
        func_004B5E18(arg0, s->fD4, func_004B7890, 1);
        func_004B5E18(arg0, s->f114, func_004B7968, 1);
        if (*D_0021DDA4 == 1) {
            func_004B5E18(arg0, s->f154, func_004B79F8, 1);
            func_004B5D68(arg0);
        }
        func_004B59B8(arg0);
        func_004B5A60(arg0);
        func_004B5B20(arg0);
        func_004B5BE0(arg0);
        func_004B5CA0(arg0);
        func_004B5E18(arg0, (void *)func_0045E038(0x239B), func_004B7B58, 1);
    } else {
        s32 lvl = D_0021DE10;
        s32 s5;
        s32 v;
        s32 s6;
        s32 s4;
        Type3 *obj;
        void *text;
        void *cb;

        s5 = 0;
        if ((lvl != 1 && lvl != 0x15) || (v = D_001F87F0[((lvl - 1) % 20) * 0x304 + 0x1C5]) > 0) {
            s5 = 1;
        }
        s6 = 0;
        if (lvl == 0xF || lvl == 0x23) {
            s6 = 1;
        }
        s4 = 0;
        obj = func_0046D428(0x2120, 0, 0xC);
        text = (void *)func_0045E038(0x102);
        cb = func_004B6D00;
        if (obj == NULL || obj->f8 == NULL || obj->f8(0) == 0) {
            s4 = 1;
        }
        func_004B5E18(arg0, text, cb, s4);
        func_004B5E18(arg0, (void *)func_0045E038(0x174), func_004B6D58, s5);
        func_004B5E18(arg0, (void *)func_0045E038(0x2F21), func_004B6E00, (s5 != 0 && s6 == 0) ? 1 : 0);
        func_004B5E18(arg0, (void *)func_0045E038(0x237A), func_004B6E58, 1);
        func_004B5E18(arg0, (void *)func_0045E038(0x106), func_004B6F70, 1);
        func_004B5E18(arg0, (void *)func_0045E038(0x107), func_004B6EB0, 1);
        func_004B5E18(arg0, (void *)func_0045E038(0x237C), func_004B6F10, 1);
    }
    func_004B5E18(arg0, (void *)func_0045E038(0x362D), func_004B6B50, 1);
    func_004B5E70(arg0, func_004B6B50, 0);
    if (func_00498D10() != 0) {
        func_00497980(1);
        func_00498D08();
    } else if (D_0021F7E8 != 0) {
        func_00497980(1);
    }
    D_0021F7E8 = 1;
}

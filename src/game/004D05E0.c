#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
} Sub4D05E0;

typedef struct {
    u8 pad0[0x70];
    Sub4D05E0 *f70;
} Obj4D05E0;

extern u8 D_003D9B68[];
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern u8 D_0021DE32;
extern u8 D_0021DE33;

extern s32 func_004983E0(void);
extern void func_004D0038(void *, s32);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_0045E038(s32);
extern void func_00505238(s32, s32);
extern s32 func_00498918(s32, s32);
extern s32 func_005056C8(s32, s32, s32, s32, s32);
extern void func_00504F68(s32, s64);

void func_004D05E0(Obj4D05E0 *arg0, s32 arg1) {
    s32 a, b, c;
    s32 flag;

    {
        void *p = D_003D9B68;
        if (D_0021EDD4 != 0 || D_0021EDD8 != 1 || func_004983E0() == 0) {
            func_004D0038(arg0, arg1);
        } else {
            func_004D0038(p, arg1);
        }
    }
    {
        s32 id = func_004A1A60(&arg0->f70->f4, 2);
        func_00505238(id, func_0045E038(0x1BA));
    }
    a = func_00498918(D_0021DE32 - 1, 1);
    b = func_00498918(D_0021DE32 - 1, 0);
    c = func_00498918(D_0021DE32 - 1, 2);
    func_005056C8(func_004A1A60(&arg0->f70->f4, 9), a, b, b, c);
    a = func_00498918(D_0021DE33 - 1, 1);
    b = func_00498918(D_0021DE33 - 1, 0);
    c = func_00498918(D_0021DE33 - 1, 2);
    func_005056C8(func_004A1A60(&arg0->f70->f4, 6), a, b, b, c);

    flag = (D_0021DE32 == 0);
    if (D_0021EDD4 == 0 && D_0021EDD8 == 1) {
        if (D_0021DE33 != 0) {
            flag = 0;
        }
    }
    func_00504F68(func_004A1A60(&arg0->f70->f4, 2), flag);
    func_00504F68(func_004A1A60(&arg0->f70->f4, 7), !flag);
    {
        s32 id = func_004A1A60(&arg0->f70->f4, 4);
        s64 show = 0;
        s32 t;
        if (flag == 0 && D_0021EDD4 == 0) {
            show = (t = D_0021EDD8 == 1);
        }
        func_00504F68(id, show);
    }
}

#include "common.h"
#include "vu0.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x30];
    vu0_q q30;
    u8 pad40[0x24];
    f32 f64[3];
    void *f70;
    u8 pad74[0x9];
    u8 f7D;
    s16 f7E;
    u8 pad80[0xE];
    s16 f8E;
    u8 pad90[0x4];
    s32 f94;
} Type2;

typedef struct {
    vu0_q q0;
    u8 pad10[0x40];
    Type2 *f50;
    u8 pad54[0xC];
    f32 f60[3];
    u8 pad6C[0x124];
    vu0_q q190;
    u8 pad1A0[0xA0];
    void *f240;
    u8 pad244[0x40];
    void *f284;
    u8 pad288[0x28];
    s16 f2B0;
    u8 pad2B2[0x1B2];
    s32 f464;
    u8 pad468[0x8];
} Type1;

typedef struct {
    u8 pad0[0x780];
} Type3;

extern Type1 D_00229D80[];
extern Type3 D_00233B10[];
u8 *D_002214F4 = 0;
extern void *D_0021DE54;
extern void *func_00510BE8(s32 arg0);
extern void func_005140F0(Hero *hero);
extern void *func_0043A518(int arg0, int arg1);
extern void func_0043D1B8(s32 arg0, s32 arg1);
extern void func_0043A988(void *arg0);
extern void func_0043A9D0__pal(s32 arg0);
extern void func_0043A068(s32 arg0);

/* Resets camera idx: calls func_005140F0 on its hero or copies two globals, replaces its view object and copies the view position */
void func_0043DDA8(s32 idx, s32 flag)
{
    Type1 *c = &D_00229D80[idx];
    u8 *hero = func_00510BE8(idx);
    Type2 *v;
    vu0_q q;

    if (*(s32 *)(hero + 0x2EFC) != 0) {
        func_005140F0((Hero *)hero);
    } else {
        c->f240 = D_002214F4;
        c->f284 = D_0021DE54;
    }
    if (c->f50 != 0) {
        c->f50->f8E = 0;
        c->f50->f7D = 0;
        c->f50->f7E = 0;
    }
    c->f50 = func_0043A518(idx, 0);
    c->f50->f94 = idx;
    c->f50->f8E = 1;
    c->f50->f70 = &D_00233B10[idx];
    c->f50->f7D = 0;
    c->f2B0 = 0;
    func_0043D1B8(idx, 1);
    if (flag != 0) {
        c->f464 = 0;
    }
    func_0043A988(c->f50);
    func_0043A9D0__pal(idx);
    v = c->f50;
    q = v->q30;
    c->q0 = q;
    vec_unpack(v->f64, q);
    vec_unpack(c->f60, c->q190);
    func_0043A068(idx);
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
/* Resets the net slot table and polls the four net objects, recording a status for each. */

typedef struct Obj {
    char _p0[0x454];
    s32 f454;
    char _p458[0x10];
    s32 f468;
    char _p46C[0x4];
    s32 f470;
    s32 f474;
} Obj;

typedef struct {
    Obj *obj;
    s32 status;
} Slot;

typedef struct {
    s32 size;
    Slot slots[4];
    s32 f24;
} SlotTable;

typedef struct {
    char _p0[0x14];
    s32 f14;
} Session;

typedef struct {
    char _p0[0x64];
    s32 (*f64)(s32);
    s32 (*f68)(s32);
} Iface;

typedef struct {
    char _p0[0x1C];
    s32 (*f1C)(s32, s32);
} Transport;

typedef struct {
    char _p0[0x40];
    s32 (*f40)(s32);
} Filter;

typedef struct {
    s32 (*f0)(Obj *, s32);
    char _p4[0x14];
    s32 (*f18)(Obj *);
} Handler;

extern void func_0011A518(void *, s32, s32);
extern Obj *func_01EA4570(u32);
extern s32 func_01EA42D8(s32);
extern s32 func_01EA7538(void);
extern s32 D_00167F70;
extern Iface *D_00167F40;
extern Session *D_00167EFC;
extern Transport *D_00167F2C;
extern Filter *D_00167F3C;
extern Handler *D_00167F30;
extern s32 D_001B1E28[4];
extern SlotTable D_001AFD80;

s32 func_01EA3B98(s32 flag) {
    s32 size = sizeof(SlotTable);
    s32 ret = 0;
    s32 r;
    u8 i;
    Obj *o;

    func_0011A518(D_001B1E28, 0, sizeof(D_001B1E28));
    func_0011A518(&D_001AFD80, 0, size);
    D_001AFD80.size = size;
    if (D_00167F70 != 0) {
        if (flag != 0) {
            r = D_00167F40->f68(D_00167EFC->f14) != 0 ? 0x25 : 0;
        } else {
            r = D_00167F40->f64(D_00167EFC->f14) != 0 ? 0x25 : 0;
        }
        if (r != 0) {
            D_001AFD80.f24 = r;
            return r;
        }
        if (D_001AFD80.f24 != 0) {
            ret = D_001AFD80.f24;
        }
    }
    for (i = 0; i < 4; i++) {
        o = func_01EA4570(i);
        D_001AFD80.slots[i].obj = o;
        D_001AFD80.slots[i].status = 0;
        if (o == 0) {
            continue;
        }
        if (o->f454 == 1 || o->f454 == 2) {
            if (o->f468 != 2) {
                r = func_01EA42D8(D_00167F2C->f1C(o->f470, flag));
                if (r != 0) {
                    D_001AFD80.slots[i].status = r;
                    ret = r;
                    continue;
                }
            }
            if (o->f474 != 0 && flag != 0) {
                r = D_00167F3C->f40(o->f474) != 0 ? 0x25 : 0;
                if (r != 0) {
                    D_001AFD80.slots[i].status = r;
                    ret = r;
                    continue;
                }
            }
            if (D_001B1E28[i] != 0) {
                D_001AFD80.slots[i].status = 0xC;
                ret = 0xC;
                continue;
            }
        }
        if (D_00167F30 != 0 && D_00167F30->f18(o) != 0) {
            r = D_00167F30->f0(o, flag);
            if (r != 0) {
                D_001AFD80.slots[i].status = r;
                ret = r;
            }
        }
    }
    func_01EA7538();
    return ret;
}

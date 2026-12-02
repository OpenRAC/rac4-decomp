/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct Obj Obj;
typedef struct { Obj *obj; s32 f4; s32 f8; s32 fC; s32 f10; } Msg;
typedef struct { s32 f0; u32 n; void *ids; } Tbl_c;
struct Obj {
    char _p0[0x40C];
    Tbl_c *f40C;
    char _p410[0x20];
    void (*f430)(Msg *);
    s32 f434;
    char _p438[0x1C];
    s32 f454;
    char _p458[0x34];
    u8 f48C;
    char _p48D[3];
    u8 f490[0x10];
    s32 f4A0;
};

extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA4570(u32 index);
extern s32 func_01EA45A0(Obj *o);
extern s32 func_01EAB2A0(void *arg0, u32 *arg1);
extern void func_01EABFF8(u32 id, Tbl_c *t);

s32 func_01EA4E10(void) {
    Msg m;
    Obj *o;
    u32 i;
    u32 t;

    i = 0;
    do {
        o = (Obj *)func_01EA4570(i);
        if (o != NULL && o->f48C != 0) {
            func_01EAB2A0(o->f490, &t);
            if (t >= 0x1F5) {
                func_0011A518(&m, 0, 0x14);
                o->f454 = 0;
                m.f10 = o->f434;
                m.obj = o;
                m.f4 = 0;
                m.f8 = 0;
                m.fC = 0;
                o->f430(&m);
                o->f48C = 0;
                if (o->f4A0 != 0) {
                    func_01EABFF8(i, o->f40C);
                }
                func_01EA45A0(o);
            }
        }
        i++;
    } while (i < 4);
    return 0;
}

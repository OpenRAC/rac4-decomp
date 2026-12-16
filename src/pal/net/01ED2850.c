/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"

typedef struct Ent {
    s32 f0;
    void *f4;
    u16 f8;
    u16 fA;
} Ent;

typedef struct Tbl {
    u8 pad0[0x14];
    u32 f14;
    u8 pad18[0x60];
    u8 f78;
    u8 pad79[0x17];
    Ent *f90;
    u8 pad94[0x1C];
    void **fB0;
} Tbl;

extern Tbl *func_01ED2458(void *s);
extern u16 *func_01ED0BE0(void *s, u8 ch);
extern void func_01ED3B08(void *o);
extern void func_01ED3B60(void *o, u8 flags, u16 seq, void *data, u32 len);
extern void *func_01ED3EA8(void);
extern void func_01ED3F48(void *o, u32 seq, void *data, u32 len);

/* Packet receive callback: routes a packet to the slot entry matching id (claiming a free 0xFFFE slot if none), or with flag 8 to the per-id object in fB0. */
void func_01ED2850__pal(u16 id, u8 ch, s32 unused, u8 flags, u16 seq, void *data, u32 len, void *s) {
    Tbl *t;
    u16 *p;
    void *o;
    u32 r;
    u32 i;
    s32 fresh;
    u32 mode;

    if (s == NULL) {
        return;
    }
    t = func_01ED2458(s);
    if (t == NULL) {
        return;
    }
    if (ch != t->f78) {
        return;
    }
    if (!(flags & 8)) {
        p = func_01ED0BE0(s, ch);
        r = t->f14;
        fresh = 0;
        for (i = 0; i < t->f14; i++) {
            if (id == p[i]) {
                r = i;
                fresh = 0;
                break;
            }
            if (id == t->f90[i].f8) {
                r = i;
                fresh = 0;
                break;
            }
            if (r == t->f14 && t->f90[i].f8 == 0xFFFE && p[i] == t->f90[i].f8) {
                fresh = 1;
                r = i;
            }
        }
        if (r != t->f14) {
            if (fresh) {
                func_01ED3B08(t->f90[r].f4);
                t->f90[r].f8 = id;
            }
            func_01ED3B60(t->f90[r].f4, flags, seq, data, len);
        }
    } else {
        flags &= ~8;
        o = t->fB0[id];
        if (o == NULL) {
            o = func_01ED3EA8();
            if (o == NULL) {
                return;
            }
            t->fB0[id] = o;
        }
        if (flags == 1) {
            mode = 0x20000000;
        } else if (flags == 2) {
            mode = 0x40000000;
        } else {
            mode = 0;
        }
        func_01ED3F48(o, mode | seq, data, len);
    }
}

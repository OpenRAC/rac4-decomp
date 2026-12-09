/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Sess {
    char _p0[0xC];
    s32 fC;
} Sess;

typedef struct Obj {
    char _p0[0x400];
    Sess *f400;
} Obj;

typedef struct Msg {
    u8 f0;
    char _p1[0x7];
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    u16 f10;
    char _p12[0x4];
    char f16[1];
} Msg;

typedef struct Ent {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    char f18[1];
} Ent;

extern s32 func_01EC8EA8(s32 a0, u32 i);
extern void *func_01EC8F68(s32 a0, u32 i);
extern void func_01ECCD48(s32 a, u32 b);
extern char *func_0011A9EC(char *, char *);

/* Copy the five counters and the name of message entry arg3->f0 into its slot
   (creating the slot when missing) while the session is in state 4 or 5. */
s32 func_01ECF568(Obj *arg0, s32 arg1, s32 arg2, Msg *arg3)
{
    u32 idx;
    Ent *e;

    if (arg0 == 0) {
        return 0x24;
    }
    if (arg0->f400 == 0) {
        return 0x24;
    }
    if ((u32)(arg0->f400->fC - 4) < 2) {
        idx = arg3->f0;
        if (idx >= 0x100) {
            return 0x24;
        }
        e = (Ent *)func_01EC8EA8((s32)arg0, idx);
        if (e == 0) {
            e = func_01EC8F68((s32)arg0, idx);
            if (e == 0) {
                return 0x24;
            }
        }
        e->f4 = arg3->f8;
        e->f8 = arg3->fA;
        e->fC = arg3->fC;
        e->f10 = arg3->fE;
        e->f14 = arg3->f10;
        func_0011A9EC(e->f18, arg3->f16);
        if (e->f0 == 0) {
            func_01ECCD48((s32)arg0, idx);
        }
    }
    return 0x24;
}

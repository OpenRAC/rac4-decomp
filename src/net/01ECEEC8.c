/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef enum { ENT_STATE0 } EntState;
typedef struct { char _p0[0xC]; EntState fC; char _p10[0x10]; s32 f20; } Ent;
typedef struct { char _p0[0xC]; s32 fC; } Slot;
typedef struct { Slot *slots[0x100]; s32 f400; s32 f404; } Tbl;

extern void func_01EA0368(void *, s32);
extern s32 func_01EA47E8(s32 *table, u32 index);
extern void func_01ECF1A0(void *arg0, u32 arg1, s32 arg2, s32 arg3);

/* Looks up the entry for msg[1], stores msg[0] in it, notifies, and for a type-5 current slot forwards msg[1..3]. */
s32 func_01ECEEC8(Tbl *arg0, s32 arg1, u32 arg2, u8 *arg3) {
    Ent *e;
    s32 idx;

    if (arg0 == 0) {
        return -1;
    }
    if (arg2 >= 256) {
        return -1;
    }
    e = (Ent *)func_01EA47E8((s32 *)arg0, arg3[1]);
    if (e == 0) {
        return -1;
    }
    if (e->f20 == 0) {
        return -1;
    }
    idx = arg0->f404;
    e->fC = arg3[0];
    if (idx == 0x100) {
        return -1;
    }
    func_01EA0368(arg0, arg3[1]);
    if (arg0->slots[idx]->fC == 5) {
        func_01ECF1A0(arg0, arg3[1], arg3[2], arg3[3]);
    }
    return 4;
}

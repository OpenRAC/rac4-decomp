/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct { char _p0[8]; s32 f8; } Ctx;
typedef struct { char _p0[0x10]; s32 f10; } Sub;
typedef struct {
    char _p0[0x80];
    Ctx *f80;
    char _p84[0x4C];
    s32 fD0;
    char _pD4[4];
    Sub *fD8;
    char _pDC[0x14];
    s32 fF0;
    char _pF4[0x8C];
    s32 f180;
} Obj;
extern void func_01F004CC(Obj *);
extern void func_01EF0B14(s32, s32);
s32 func_01EF0550(s32, s32);
/* Empties the table and frees its heap blocks, including the player record, then releases the
   object at +0x180. */
void func_01F00574(Obj *table) {
    func_01F004CC(table);
    func_01EF0550(table->f80->f8, table->fD0);
    if (table->fF0 != 0) {
        func_01EF0550(table->f80->f8, table->fF0);
    }
    if (table->fD8 != 0) {
        if (table->fD8->f10 != 0) {
            func_01EF0550(table->f80->f8, table->fD8->f10);
        }
        func_01EF0550(table->f80->f8, (s32)table->fD8);
    }
    if (table->f180 != 0) {
        func_01EF0B14(table->f180, 3);
    }
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/net.h"

typedef struct { s32 a; s32 _4; s32 b; char _pC[0xC]; } Slot;
typedef struct {
    void *vt;
    char _p4[0xB4];
    char fB8[0x8B90 - 0xB8];
    Slot slots[2];
    char _p8BC0[4];
    char f8BC4[4];
} Obj;
extern char D_00170F30[];
extern void func_01F08888(Obj *);
extern s32 web_get_heap(void);
extern void func_01EF0550(s32, s32);
extern void func_01EF0B14(void *, s32);
extern void func_01EE9E54(void *, s32);
extern void func_01F08498(Obj *);

/* Destructor: releases both entries and the other members and frees the object when bit 0 of
   flags is set. */
void func_01F084C8(Obj *self, u32 flags) {
    s32 i;
    self->vt = D_00170F30;
    func_01F08888(self);
    for (i = 0; i < 2; i++) {
        if (self->slots[i].b != 0) {
            func_01EF0550(web_get_heap(), self->slots[i].b);
            self->slots[i].b = 0;
            self->slots[i].a = 0;
        }
    }
    func_01EF0B14(self->f8BC4, 2);
    func_01EE9E54(self->fB8, 2);
    if (flags & 1) {
        func_01F08498(self);
    }
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    s32 f0, f4; void *f8; s32 fC, f10, f14;
} Entry;

typedef struct {
    void *vtbl;
    char pad4[0xB4];
    char sub[0x8B7C - 0xB8];
    s32 f8B7C;
    s32 f8B80;
    char pad8B84[0xC];
    Entry entries[2];
    s32 f8BC0;
    char f8BC4[4];
} Obj;

extern u8 D_00170F30[];
extern u8 D_0019E470[];
void func_01EE9D90(void *, s32, s32);
void func_01EF0ADC(void *, s32);
void func_01F0C090(void *, s32);
void func_01F088BC(void *, s32);

/* Constructs the object: clears its two entries, then gives each half of the item count. */
void func_01F085A8(Obj *o, s32 a1, s32 a2, s32 a3, s32 t0, s32 x, s32 y, u32 n) {
    Entry *e;
    s32 i;
    u32 half;

    o->vtbl = D_00170F30;
    func_01EE9D90(o->sub, y, 2);
    e = o->entries;
    for (i = 1; i != -1; i--) {
        e->f0 = 0;
        e->f4 = 0;
        e->f8 = 0;
        e->fC = 0;
        e->f10 = 0;
        e->f14 = -1;
        e++;
    }
    func_01EF0ADC(o->f8BC4, 0);
    if (x == 0) {
        func_01F0C090(D_0019E470, 0x5E);
    }
    o->f8BC0 = x;
    o->f8B7C = 0;
    func_01F088BC(o, 0);
    o->f8B80 = 0;
    if (n < 2) {
        func_01F0C090(D_0019E470, 0x67);
    }
    half = n >> 1;
    if (half == 0) {
        func_01F0C090(D_0019E470, 0x6A);
    }
    for (i = 0; i < 2; i++) {
        o->entries[i].f8 = 0;
        o->entries[i].f0 = half;
    }
}

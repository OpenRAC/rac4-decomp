/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

typedef struct { void *p; s32 z; } Key8;
extern u8 D_0019B170[];
extern void func_01F07094(s32, Key8 *);

/* Passes a0 and a stack copy of the constant 8-byte key { &D_0019B170, 0 } to func_01F07094.
   The initializer must be a local constant (gcc copies it from an anonymous .rodata object with
   unsplit "ldl $2,$LC0+7" macros = retail's lui $at per load); a named extern gives la + ldl. */
void func_01EE5234(s32 a0) {
    Key8 k = { D_0019B170, 0 };
    func_01F07094(a0, &k);
}

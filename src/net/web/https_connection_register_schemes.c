/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { void *p; s32 z; } Key8;
extern u8 str_https[];
extern void urischeme_register(s32, Key8 *);

/* Passes a0 and a stack copy of the constant 8-byte key { &`str_https`, 0 } to `urischeme_register`.
   The initializer must be a local constant (gcc copies it from an anonymous .rodata object with
   unsplit "ldl $2,$LC0+7" macros = retail's lui $at per load); a named extern gives la + ldl. */
void https_connection_register_schemes(s32 a0) {
    Key8 k = { str_https, 0 };
    urischeme_register(a0, &k);
}

/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5570 (src/levels/39_multiplayer_menu/L39_004F5540.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct S { u8 pad[0xC]; s32 count; } S;

/* Stores the word at +0xC of a in *out and returns 0xB when it is zero, otherwise 0. */
s32 func_003FDB90(S *rec, s32 *out) {
    s32 count = rec->count;
    *out = count;
    return count == 0 ? 0xB : 0;
}

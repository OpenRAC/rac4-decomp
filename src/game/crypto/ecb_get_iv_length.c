/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5C28 (src/levels/39_multiplayer_menu/L39_004F5C28.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

typedef struct S { s32 f0; s32 v; } S;

/* Stores the word at +4 of a in *out and returns 0xB when it is zero, otherwise 0. Same as get_value_or_error_0xB for another record type. */
s32 ecb_get_iv_length(S *rec, s32 *out) {
    s32 value = rec->v;
    *out = value;
    return value == 0 ? 0xB : 0;
}

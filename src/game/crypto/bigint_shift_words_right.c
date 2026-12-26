#include "common.h"
#include "names/game.h"
/* Ported from rac3-decomp's func_L39_00515030 (src/levels/39_multiplayer_menu/L39_005103A0.c, GPL-3.0), the same code in both games. */

extern s32 mem_move_checked(void *, void *, s32);
typedef struct { s32 capacity; s32 count; long *words; } BigInt;
/* Drops the lowest words of a big number, as many as shift; if none remain it becomes the single
   word 0. */
s32 bigint_shift_words_right(s32 shift, BigInt *number) {
    long *d;
    s32 i = shift * 8;
    s32 n = number->count - shift;
    s32 bytes = n * 8;
    number->count = n;
    if (n <= 0) {
        d = number->words;
        do {
            i = 1;
            number->count = i;
            *d = 0;
        } while (0);
        return 0;
    }
    d = number->words;
    mem_move_checked(d, (u8 *) d + i, bytes);
    return 0;
}

/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} BigInt;

extern s32 bigint_grow_discard(s32, BigInt *);

s32 bigint_set_word(u64 value, BigInt *num) {
    s32 err;

    if (num->capacity <= 0) {
        err = bigint_grow_discard(2, num);
        if (err != 0) {
            return err;
        }
    }
    num->words[0] = value;
    num->count = 1;
    return 0;
}

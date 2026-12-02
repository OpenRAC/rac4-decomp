/* cflags: @ee29 -O2 -G0 */
/* SIZE ours 264 / disc 276. Grows the word array if necessary, clears the added words and sets the bit. The compiler shares the expansion count with the zeroing loop.
 * Reproduce with tools/check_func.py --version pal func_L00_00547450.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00547450
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00547450.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 264 / disc 280. */
#include "common.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} PalBigInteger;

extern PalBigInteger *func_L00_005382C8(PalBigInteger *, s32);

s32 func_L00_00547450(PalBigInteger *integer, s32 bit)
{
    s32 index = bit / 64;
    s32 position = bit % 64;
    s32 i;

    if (index >= integer->count) {
        s32 required = index + 1;
        if (integer->capacity < required) {
            if (func_L00_005382C8(integer, required) == NULL) {
                return 0;
            }
        } else if (integer == NULL) {
            return 0;
        }
        for (i = integer->count; i < required; i++) {
            integer->words[i] = 0;
        }
        integer->count = required;
    }
    integer->words[index] |= 1UL << position;
    return 1;
}

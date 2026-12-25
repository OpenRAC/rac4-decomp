/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[8];
    s32 f8;
} State;

/* Returns 6 when buffered input remains (the word at +8), else 0. */
s32 rsa_public_final(State *key)
{
    if (key->f8 != 0) {
        return 6;
    }
    key->f8 = 0;
    return 0;
}

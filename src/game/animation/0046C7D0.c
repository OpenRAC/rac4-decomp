#include "common.h"
#include "names/game.h"

typedef struct Type1 {
    u8 pad0[8];
    struct Type1 *f8;
} Type1;

typedef struct {
    u8 pad0[0x55];
    u8 f55;
    u8 pad1[6];
    Type1 *f5C;
} Type2;

extern void fill_words(Type1 *, s32, s32);

/* Unlinks a joint modifier from the moby's list, clears the moby's flag when the list empties,
   and zeroes the modifier. */
void func_0046C7D0(Type2 *moby, Type1 *modifier)
{
    Type1 *previous;

    if (modifier == 0) {
        return;
    }
    if (moby->f5C == modifier) {
        moby->f5C = modifier->f8;
    } else {
        if (moby->f5C == 0) {
            goto empty;
        }
        previous = moby->f5C;
        while (previous->f8 != 0 && previous->f8 != modifier) {
            previous = previous->f8;
        }
        if (previous->f8 == modifier) {
            previous->f8 = modifier->f8;
        }
    }
    if (moby->f5C != 0) {
        goto call;
    }
empty:
    moby->f55 &= 0x7F;
call:
    fill_words(modifier, 0, 0x40);
}

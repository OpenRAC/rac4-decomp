/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00510EB0. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} Number;

/* Exchange the owned words and their sizes. */
s32 bn_swap_words(Number *left, Number *right)
{
    Number old;

    old.words = left->words;
    left->words = right->words;
    old.capacity = left->capacity;
    left->capacity = right->capacity;
    old.count = left->count;
    left->count = right->count;
    right->words = old.words;
    right->capacity = old.capacity;
    right->count = old.count;
    return 0;
}

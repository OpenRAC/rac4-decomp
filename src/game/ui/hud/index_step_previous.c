#include "common.h"
#include "names/game.h"

typedef s32 (*Type1)(s32);

/* Steps the index back by one, wrapping at count, and keeps going while the predicate rejects
   it. Returns 1 if the index changed. */
s32 index_step_previous(s32 *index_ptr, s32 count, Type1 predicate)
{
    s32 index = *index_ptr;
    index += count;
    index--;
    index %= count;
    if (predicate) {
        while (index != *index_ptr) {
            if (predicate(index))
                break;
            index += count;
            index--;
            index %= count;
        }
    }
    if (index != *index_ptr) {
        *index_ptr = index;
        return 1;
    }
    return 0;
}

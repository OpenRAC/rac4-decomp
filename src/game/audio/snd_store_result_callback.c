#include "common.h"
#include "names/game.h"

/* Sound completion callback that stores the result through the pointer given as the user value,
   if it is not null. */
void snd_store_result_callback(s32 result, s64 user) {
    s32 *destination;

    destination = (s32 *) (s32) user;
    if (destination != 0) {
        *destination = result;
    }
}

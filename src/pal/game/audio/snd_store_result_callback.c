#include "common.h"
#include "names/pal/game.h"

/* Sound completion callback that stores the result through the pointer given as the user value,
   if it is not null. */
void snd_store_result_callback(s32 value, s64 argument)
{
    s32 *destination = (s32 *)(s32)argument;

    if (destination != NULL) {
        *destination = value;
    }
}

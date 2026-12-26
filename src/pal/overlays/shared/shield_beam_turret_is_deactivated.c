/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

s64 shield_beam_turret_is_deactivated(void *arg0)
{
    s64 result = 0;
    if ((*((u8 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0xAC)))) + 600))) == 0) {
        int matches = (*((u8 *) (((u8 *) arg0) + 0x20))) == 9;
        result = matches;
    }
    return result;
}

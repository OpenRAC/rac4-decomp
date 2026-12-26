/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int s128 __attribute__((mode(TI)));
extern s64 gravity_get_direction(s128);

/* Passes the quadword at +0x10 of the object, probably its position, to `gravity_get_direction` and
   returns the result. */
s64 moby_get_gravity_direction(void *object)
{
    return gravity_get_direction(*(s128 *)((u8 *)object + 0x10));
}
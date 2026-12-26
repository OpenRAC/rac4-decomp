/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef int s128 __attribute__((mode(TI)));
extern s64 gravity_move_point(s128);

/* Passes the quadword at +0x10 of the object, probably its position, to `gravity_move_point` and
   returns the result. */
s64 moby_gravity_move_point(void *object)
{
    return gravity_move_point(*(s128 *)((u8 *)object + 0x10));
}
/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char vehicle_shield_interface;

/* Returns the interface of the vehicle shield and writes its size, only for the second argument 0. */
void *vehicle_shield_get_interface(long a1, long a2, int *a3)
{
    if (a2) return 0;
    *a3 = 4;
    return &vehicle_shield_interface;
}

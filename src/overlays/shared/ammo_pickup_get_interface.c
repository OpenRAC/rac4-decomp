/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char ammo_pickup_interface;

/* Returns the address of `ammo_pickup_interface` and writes 4 to *size when type is 0, else returns 0. */
void *ammo_pickup_get_interface(long a1, long type, int *size)
{
    if (type) return 0;
    *size = 4;
    return &ammo_pickup_interface;
}

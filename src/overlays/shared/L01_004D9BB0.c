/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
extern char vehicle_dropped_trap_interface;

/* Return the address and write its size only when the second argument is zero. */
void *func_L01_004D9BB0(long a1, long a2, int *a3)
{
    if (a2) return 0;
    *a3 = 4;
    return &vehicle_dropped_trap_interface;
}

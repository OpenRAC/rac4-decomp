/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char shot_light_spawner_interface;

/* Return the address and write its size only when the second argument is zero. */
void *shot_light_get_interface(long a1, long index, int *size)
{
    if (index) return 0;
    *size = 4;
    return &shot_light_spawner_interface;
}

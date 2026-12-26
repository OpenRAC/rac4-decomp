#include "common.h"
#include "names/game.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

extern void moby_spray_spinning_sparks(void *object, Quadword position, s32 count,
                          f32 radius, f32 speed, f32 spread);

/* Calls `moby_spray_spinning_sparks` once for the object with the 16 bytes at 0x40 of its private data and the
   values 1.2, 0.3 and 0.5. */
void moby_spray_stored_sparks(char *moby)
{
    char *vars = *(char **)(moby + 0xAC);

    moby_spray_spinning_sparks(moby, *(Quadword *)(vars + 0x40), 1,
                  1.2f, 0.3f, 0.5f);
}

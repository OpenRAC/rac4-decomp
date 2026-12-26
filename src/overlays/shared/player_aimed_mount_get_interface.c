/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern char player_aimed_mount_interface;

/* When the second argument is zero, writes 4 to the size output and returns the address of
   `player_aimed_mount_interface`; otherwise returns 0. */
void *player_aimed_mount_get_interface(long a1, long a2, int *size_out)
{
    if (a2) return 0;
    *size_out = 4;
    return &player_aimed_mount_interface;
}

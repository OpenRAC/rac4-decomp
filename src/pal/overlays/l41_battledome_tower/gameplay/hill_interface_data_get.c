/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "pal/l41_descriptor_state.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

extern s32 is_multiplayer;
extern char str_hvd[];

/* Returns the address of a 20-byte block and stores its size, only for selector 0 while a hill
   moby exists and `is_multiplayer` is 1; otherwise returns 0. */
void *hill_interface_data_get(s32 arg0, s32 selector, s32 *out_size)
{
    if (is_multiplayer != 1 || hill_moby_l41 == NULL)
        return 0;
    if (selector == 0) {
        *out_size = 20;
        return str_hvd;
    }
    return 0;
}
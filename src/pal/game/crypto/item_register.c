/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515E00. */
#include "common.h"
#include "names/pal/game.h"

extern s32 item_list_append();

/* Appends a block and its size to an item list with no destructor. */
s32 item_register(s32 list, s32 size, void *block)
{
    return ((s32 (*)(s32, s32, void *, s32))item_list_append)(list, size, block, 0);
}

#include "common.h"
#include "names/game.h"

s32 title_get_buffer_base();                                /* extern */

/* Returns the address from `title_get_buffer_base` plus index times 0xD0800. */
s32 title_get_buffer(s32 index) {
    return title_get_buffer_base() + (index * 0xD0800);
}

/* cflags: -mno-split-addresses */
#include "ui_object.h"
#include "names/game.h"

/* Adds an element group under the key to the current page. */
s32 gui_group_create(u32 key)
{
    return gui_container_create(key);
}

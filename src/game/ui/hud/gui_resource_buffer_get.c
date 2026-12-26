#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 gui_resource_shared_buffer[];

/* Returns the address of the buffer at D_00270CC0. */
void *gui_resource_buffer_get(void) {
    return gui_resource_shared_buffer;
}

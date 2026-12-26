#include "common.h"
#include "names/game.h"

s32 hud_image_buffer_get();

/* Returns the address 0x18C00 bytes into the block that `hud_image_buffer_get` allocates on first use. */
s32 hud_image_buffer_get_upper(void) {
    return hud_image_buffer_get() + 0x18C00;
}

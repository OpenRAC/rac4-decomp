#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
s32 hud_image_buffer_allocated = 0;
void *hud_image_buffer_address = 0;
extern void *hud_image_buffer_memory[];
extern void *placement_new(s32, void *);

/* Caches the returned block on first use. */
void *hud_image_buffer_get(void)
{
    if (!hud_image_buffer_allocated) {
        hud_image_buffer_address = placement_new(0x39400, hud_image_buffer_memory[0]);
        hud_image_buffer_allocated = 1;
    }
    return hud_image_buffer_address;
}

#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct HudBuffer {
    s32 f0;
    char *next_free, *end;
} HudBuffer;
extern HudBuffer hud_texture_tables[];
extern void hud_buffer_init(void);

/* Allocate an aligned block from the initialized linear buffer. */
void *hud_buffer_alloc(s32 size)
{
    char *result;
    if (!hud_texture_tables[0].next_free)
        hud_buffer_init();
    if (hud_texture_tables[0].end - hud_texture_tables[0].next_free < size)
        return 0;
    result = hud_texture_tables[0].next_free;
    size = (size + 15) & ~15u;
    hud_texture_tables[0].next_free += size;
    return result;
}

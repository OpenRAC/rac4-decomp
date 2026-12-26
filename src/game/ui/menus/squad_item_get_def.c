#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 bytes[16];
} Entry;

extern Entry squad_item_defs[];

/* Returns entry index of the table of 16-byte records at `squad_item_defs`, or NULL when the index is
   17 or more. */
void * squad_item_get_def(u32 index)
{
    if (index < 17) {
        return &squad_item_defs[index];
    }
    return NULL;
}

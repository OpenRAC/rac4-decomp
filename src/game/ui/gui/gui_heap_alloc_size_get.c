#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_heap_alloc_size;

/* Returns the size set for the element about to be allocated. */
s32 gui_heap_alloc_size_get(void) {
    return gui_heap_alloc_size;
}

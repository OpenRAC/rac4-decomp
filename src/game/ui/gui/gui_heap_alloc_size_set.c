#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_heap_alloc_size;

/* Sets the size in bytes of the element about to be allocated. */
void gui_heap_alloc_size_set(s32 size) {
    gui_heap_alloc_size = size;
}

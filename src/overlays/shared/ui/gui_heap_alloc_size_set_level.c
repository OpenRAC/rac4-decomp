#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_heap_alloc_size_level;

/* Sets the size in bytes of the GUI element about to be allocated. */
void gui_heap_alloc_size_set_level(s32 size) {
    gui_heap_alloc_size_level = size;
}

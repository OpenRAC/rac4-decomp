#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_heap_alloc_size_level;

/* Returns the size set for the GUI element about to be allocated. */
s32 gui_heap_alloc_size_get_level(void) {
    return gui_heap_alloc_size_level;
}

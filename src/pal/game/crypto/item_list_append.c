/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515E18. */
#include "common.h"
#include "names/pal/game.h"

extern void *lib_malloc(s32);
extern void mem_copy_checked(void *, void *, s32);
extern void lib_free(void *);
typedef struct { s32 count; u32 capacity; u32 items; } ItemList;

/* Appends a block, size and destructor to an item list, growing its array of 12 byte entries by
   ten when full. Returns 0 or 600. */
s32 item_list_append(ItemList *list, s32 size, s32 block, s32 destroy) {
    s32 n = list->count;
    s32 new_capacity = n + 10;
    s32 new_words = new_capacity * 3;
    if (list->capacity < n + 1) {
        u32 items = (u32)lib_malloc(new_words << 2);
        if (items == 0) {
            return 600;
        }
        mem_copy_checked((void *)items, (void *)list->items, (list->count * 3) << 2);
        lib_free((void *)list->items);
        list->items = items;
        list->capacity = new_capacity;
        n = list->count;
    }
    *(s32 *)(((n * 3) << 2) + list->items) = block;
    *(s32 *)(((list->count * 3) << 2) + list->items + 4) = size;
    *(s32 *)(((list->count++ * 3) << 2) + list->items + 8) = destroy;
    return 0;
}

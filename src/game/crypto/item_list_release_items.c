/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { void *block; s32 size; void (*destroy)(void *); } Item;
typedef struct { s32 count; s32 f4; Item *items; } ItemList;
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
/* Releases each registered block with its own destructor, or frees it (wiping it first when
   clear is set), and empties the list. */
void item_list_release_items(ItemList *list, s32 clear) {
    s32 n = list->count;
    s32 left;
    Item *entry = list->items;
    while (left = n, n--, left != 0) {
        if (entry->block != 0) {
            if (entry->destroy != 0) {
                entry->destroy(entry->block);
            } else {
                if (clear != 0) {
                    mem_set_checked(entry->block, 0, entry->size);
                }
                lib_free(entry->block);
            }
            entry->block = 0;
        }
        entry++;
    }
    list->count = 0;
}

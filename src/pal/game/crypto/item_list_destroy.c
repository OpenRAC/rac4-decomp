/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[8];
    void *items;
} ItemList;

extern void item_list_release_items(ItemList *, s32);
extern void lib_free(void *);

/* Frees every block of an item list, then the item array and the list, and clears the pointer.
   Returns 0. */
s32 item_list_destroy(ItemList **list_ref)
{
    item_list_release_items(*list_ref, 0);
    lib_free((*list_ref)->items);
    lib_free(*list_ref);
    *list_ref = NULL;
    return 0;
}

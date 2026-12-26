/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void entry_list_clear(void *);
extern s32 mem_set_checked(void *, s32, s32);

/* Empties a list object: clears its first 12 bytes and the eight bytes after them. */
s32 entry_list_init(u8 *list)
{
    entry_list_clear(list);
    return mem_set_checked(list + 12, 0, 8);
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void *mem_set_checked(void *, s32, u32);
// Clears 0xC bytes and returns the destination.
void *entry_list_clear(void *p) {
    return mem_set_checked(p, 0, 0xC);
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void func_003FE7D0(void *);
extern s32 func_00403308(void *, s32, s32);

/* Empties a list object: clears its first 12 bytes and the eight bytes after them. */
s32 entry_list_init(u8 *list)
{
    func_003FE7D0(list);
    return func_00403308(list + 12, 0, 8);
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 item_alloc_register(s32, s32, s32);
extern void mem_copy_checked(s32 a0, s32 a1, s32 a2);
/* Allocates and registers a block of the given size and copies the source into it. Returns 0 or
   the error. */
s32 item_alloc_copy_register(s32 list, s32 size, s32 source, s32 *block_out) {
    s32 error = item_alloc_register(list, size, (s32)block_out);
    if (error != 0) {
        return error;
    }
    mem_copy_checked(*block_out, source, size);
    return 0;
}

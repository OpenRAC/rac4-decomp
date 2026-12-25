/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 lib_malloc(s32 value);
s32 item_register(s32, s32, s32);
extern s32 lib_free(s32);
/* Allocates a block of the given size, stores its pointer and registers it with the list,
   freeing it if that fails. Returns 0 or an error (0x258 when out of memory). */
s32 item_alloc_register(s32 list, s32 size, s32 *block_out) {
    s32 error;
    s32 block = lib_malloc(size);
    *block_out = block;
    if (block == 0) {
        return 0x258;
    }
    error = item_register(list, size, block);
    if (error != 0) {
        lib_free(*block_out);
    }
    return error;
}

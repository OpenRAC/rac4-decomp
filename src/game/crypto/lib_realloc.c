/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 lib_malloc(s32);
s32 _sce_dnas_realloc(s32, s32);
void _sce_dnas_free(s32);
/* Resizes the block a to b bytes (allocating when a is null) and frees the old block when the
   resize fails. */
s32 lib_realloc(s32 block, s32 size) {
    s32 new_block;
    if (block == 0) {
        return lib_malloc(size);
    }
    new_block = _sce_dnas_realloc(block, size ? size : 1);
    if (new_block == 0) {
        _sce_dnas_free(block);
    }
    return new_block;
}

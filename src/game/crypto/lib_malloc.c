/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 _sce_dnas_malloc(s32);

/* Allocates value bytes from the library heap, asking for 1 when value is 0. */
s32 lib_malloc(s32 size)
{
    return _sce_dnas_malloc(size == 0 ? 1 : size);
}

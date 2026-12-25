/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void pool_free_all(void *);
extern s32 lib_free(s32);

/* Frees every allocation the pool tracks, then the tracking table itself. */
s32 pool_destroy(u8 *pool)
{
    pool_free_all(pool);
    return lib_free(*(s32 *)(pool + 8));
}

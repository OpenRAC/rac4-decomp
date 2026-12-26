/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 lib_strcmp_resident(const s8 *, const s8 *);

/* Compares two strings. */
s32 lib_strcmp_forward(const s8 *left, const s8 *right)
{
    return lib_strcmp_resident(left, right);
}

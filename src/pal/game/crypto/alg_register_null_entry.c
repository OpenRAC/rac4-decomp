/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 entry_list_append(void *, s32, void *);

s32 alg_register_null_entry(s32 method, void *object)
{
    return entry_list_append(object, method, NULL);
}

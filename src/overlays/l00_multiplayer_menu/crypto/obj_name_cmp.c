/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 *funcs;
} Table;

extern Table *obj_name_cmp_funcs;
extern s32 libc_strcmp(s32 *a, s32 *b);

/* Compares two name records by type, then with the type's registered compare function or a
   string compare of the names. */
/* Dispatch the pair by its first word through the registered table, or fall back
   to the default handler.  Returns the difference when the words do not match. */
s32 obj_name_cmp(s32 **a, s32 **b)
{
    s32 type = *(s32 *)a;
    s32 difference = type - *(s32 *)b;
    Table *funcs;

    if (difference != 0) {
        return difference;
    }
    funcs = obj_name_cmp_funcs;
    if (funcs != 0 && type < funcs->count) {
        return ((s32 (*)(s32 *, s32 *))funcs->funcs[type])(a[2], b[2]);
    }
    return libc_strcmp(a[2], b[2]);
}

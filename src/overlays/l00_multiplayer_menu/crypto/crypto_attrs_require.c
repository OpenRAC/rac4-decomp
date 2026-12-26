/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Record Record;
typedef struct Container Container;
extern s32 crypto_attrs_find(Container *container, u32 category, u32 key,
                             s32 *cursor, Record **output, u32 flags);

/* Checks that every id in the zero-terminated list exists in the group. Returns 0 or the first
   lookup error. */
s32 crypto_attrs_require(Container *attrs, u32 group, const u32 *ids)
{
    s32 cursor = 0;
    Record *record;
    s32 status;

    while (*ids != 0) {
        status = crypto_attrs_find(attrs, group, *ids,
                                   &cursor, &record, 4);
        if (status != 0)
            return status;
        ++ids;
    }
    return 0;
}

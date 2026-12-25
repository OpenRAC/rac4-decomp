/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Entry;

typedef struct {
    s32 f0;
    s32 f4;
    Entry *f8;
} Table;

Entry *func_00413AB8__pal(Table *table, s32 key)
{
    u32 count;
    Entry *entry;

    if (key == 0) {
        return NULL;
    }
    count = table->f0;
    entry = table->f8;
    while (count-- > 0) {
        if (entry->f0 == key) {
            return entry;
        }
        entry++;
    }
    return NULL;
}

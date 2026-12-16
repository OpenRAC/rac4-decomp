/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F5F38. */
#include "common.h"

typedef struct {
    void *key;
    void *value;
} Entry;

typedef struct {
    u8 pad0[0xC];
    u32 count;
    const Entry *entries;
} EntryTable;

/* Look up a key and write the associated value when it is present. */
s32 func_003FE788__pal(const EntryTable *table, void **out, const void *key)
{
    u32 index;

    for (index = 0; index < table->count; index++) {
        if (table->entries[index].key == key) {
            *out = table->entries[index].value;
            return 0;
        }
    }
    return 0x217;
}

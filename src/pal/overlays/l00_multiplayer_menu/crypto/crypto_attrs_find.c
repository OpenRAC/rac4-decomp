/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 key;
    s32 subkey;
    u8 pad08[8];
    s32 kind;
} MenuPropertyEntry;

typedef struct MenuPropertyTable {
    s32 pad00;
    s32 count;
    s32 pad08;
    MenuPropertyEntry **entries;
} MenuPropertyTable;

/* Search from the cursor. Bit 2 permits one wrap to the start of the table. */
s32 crypto_attrs_find(MenuPropertyTable *table, s32 key, s32 subkey, s32 *cursor, MenuPropertyEntry **out, s32 flags)
{
    s32 start, i, foundKey, foundSubkey;
    MenuPropertyEntry *entry;

    if (!table || !table->count) {
        *out = NULL;
        return 1;
    }
    start = cursor ? *cursor : 0;
    if (start > table->count)
        start = table->count - 1;
    foundKey = !key;
    foundSubkey = !subkey;
    i = start;
    do {
        if (foundKey || foundSubkey)
            break;
        if (i >= table->count) {
            if (!(flags & 4))
                break;
            i = 0;
            flags &= ~4;
        }
        entry = table->entries[i];
        if (key == entry->key && subkey == entry->subkey) {
            foundKey = foundSubkey = 1;
            break;
        }
        i++;
    } while (i != start);

    if (foundKey && foundSubkey) {
        *out = table->entries[i];
        if (cursor)
            *cursor = i + 1;
        return 0;
    }
    *out = NULL;
    return 1;
}

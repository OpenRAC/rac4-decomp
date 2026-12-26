/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

struct Record;
struct Container;
struct Record {
    s32 group;
    s32 id;
};
struct Container {
    u8 pad0[4];
    s32 count;
    u8 pad8[4];
    struct Record **items;
};

/* Find group and id in list from the optional cursor. Flag 4 permits
 * wraparound. Return zero with the entry in out and advance cursor, or 1 with a null result. */
s32 crypto_attrs_find(struct Container *list, u32 group, u32 id, s32 *cursor, struct Record **out, u32 flags)
{
    s32 index;
    s32 start;
    s32 group_match;
    s32 id_match;
    struct Record *entry;

    if (list == 0 || list->count == 0) {
        *out = 0;
        return 1;
    }
    start = 0;
    if (cursor != 0) {
        start = *cursor;
    }
    if (list->count < start) {
        start = list->count - 1;
    }
    group_match = group == 0;
    id_match = id == 0;
    index = start;
    while (!group_match && !id_match) {
        if (index >= list->count) {
            if (!(flags & 4)) {
                break;
            }
            index = 0;
            flags = (s32)flags & ~4;
        }
        entry = list->items[index];
        if (group == entry->group && id == entry->id) {
            id_match = 1;
            group_match = 1;
            break;
        }
        index++;
        if (index == start) {
            break;
        }
    }
    if (group_match && id_match) {
        *out = list->items[index];
        if (cursor != 0) {
            *cursor = index + 1;
        }
        return 0;
    }
    *out = 0;
    return 1;
}

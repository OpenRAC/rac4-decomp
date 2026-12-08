/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad00[0x28];
    void *value;
} LookupValue;

typedef struct {
    u8 pad00[8];
    LookupValue *link;
} LookupEntry;

extern void *func_01EE3974(void **object, const u8 *name);

void *func_01EE39E0(void **object, const u8 *name)
{
    LookupEntry *entry = func_01EE3974(object, name);
    LookupValue *link;

    if (entry == NULL) {
        return entry;
    }
    link = entry->link;
    if (link == NULL) {
        return link;
    }
    return link->value;
}

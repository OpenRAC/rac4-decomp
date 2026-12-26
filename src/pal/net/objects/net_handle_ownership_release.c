/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 source;
    s32 status;
    s32 index;
    s32 operation;
    void *context;
} Change;

typedef struct {
    u8 pad00[0x404];
    s32 current;
    u8 pad408[0x70];
    void (*notify)(Change *);
    void *context;
} Group;

typedef struct {
    u8 pad00[0xC];
    s32 status;
    s32 id;
} Entry;

typedef struct {
    u8 pad00[0x138];
    s32 source;
} GroupState;

extern GroupState *net_object_context;
extern s32 net_object_get(u32);
extern s32 net_object_link(u32);
extern void net_object_call_owner_handler(s32, s32, u32);
extern void *libc_memset(void *, s32, u32);

/* Clear the selected entry and deliver the group change. */
s32 net_handle_ownership_release(Group *group, s32 unused, s32 flags, u16 *index)
{
    Entry *entry;
    Change change;

    if (!index)
        return -1;
    entry = (Entry *)net_object_get(*index);
    if (!entry)
        return 2;
    entry->status = -1;
    if (group->current == entry->id)
        net_object_link(*index);
    if (!group->notify) {
        net_object_call_owner_handler(entry->status, *index, (u32)-2);
    } else {
        s32 status;

        libc_memset(&change, 0, sizeof(change));
        status = entry->status;
        change.source = net_object_context->source;
        change.status = status;
        change.index = *index;
        change.operation = 4;
        change.context = group->context;
        group->notify(&change);
    }
    return 2;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    s32 first;
    u32 count;
} GroupRecord;

extern s32 net_client_record_get(s32 group, u32 index);
extern s32 dme_alloc_zeroed(u32 size);
extern void dme_free_slot(s32 *address);
extern s32 dme_ring_init(NetTransferQueue *queue, s64 size, s32 address);

/* Find an available transfer record and allocate its storage. */
s32 net_stream_create(s32 *out, s32 size, s32 value, u32 scope, s32 type, s32 target, s32 tag, s32 first, s32 last)
{
    NetGroupIndexContext *group;
    GroupRecord *range;
    NetStreamRecord *entry;
    u32 i;
    s32 index;
    u32 limit;

    if (out == NULL)
        return 0x17;
    *out = -1;
    if (size < 0)
        return 0x17;
    if (value < 0)
        return 0x17;
    group = net_context.session;
    if (group == NULL)
        return 0xF;
    limit = net_context.stream_type_count;
    if (scope >= limit)
        return 0x17;
    if (group->local_client == 0x100)
        return 0x15;
    range = (GroupRecord *)net_client_record_get((s32)group, group->local_client);
    if (range == NULL)
        return 0x15;
    if (range->count)
        goto scan;
    return 0x14;
allocationFailed:
    entry->f0 = 0;
    return 0x16;
queueFailed:
    dme_free_slot(&entry->f10);
    return 0x14;
scan:
    i = 0;
    if (i < range->count) do {
        index = i++ + range->first;
        entry = net_stream_table_get(index);
        if (entry == NULL)
            break;
        if (entry->f0 != 2) {
            entry->f10 = dme_alloc_zeroed(size);
            if (entry->f10 == 0) {
                goto allocationFailed;
            }
            if (dme_ring_init(&entry->queue, size, entry->f10) != 0) {
                goto queueFailed;
            }
            entry->f0 = 2;
            entry->f24 = first;
            entry->owner_client = group->local_client;
            entry->f20 = value;
            entry->stream_type = scope;
            entry->is_buffered = type;
            entry->f26 = last;
            entry->data_end = entry->f10 + size;
            entry->f18 = entry->f10;
            entry->overwrite_oldest = tag;
            entry->target_client = target;
            entry->close_pending = 0;
            entry->last_receive_time = 0;
            entry->f1C = 0;
            if (target == -1)
                entry->has_no_target = 1;
            else
                entry->has_no_target = 0;
            *out = index;
            return 0;
        }
    } while (i < range->count);
    return 0x14;
}

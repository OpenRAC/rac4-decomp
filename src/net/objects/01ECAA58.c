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

extern s32 func_01EC8EA8(s32 group, u32 index);
extern s32 dme_alloc_zeroed(u32 size);
extern void dme_free_slot(s32 *address);
extern s32 dme_ring_init(NetTransferQueue *queue, s64 size, s32 address);

/* Find an available transfer record and allocate its storage. */
s32 func_01ECAA58(s32 *out, s32 size, s32 value, u32 scope, s32 type, s32 target, s32 tag, s32 first, s32 last)
{
    NetGroupIndexContext *group;
    GroupRecord *range;
    Ent *entry;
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
    group = net_context.f138;
    if (group == NULL)
        return 0xF;
    limit = net_context.f11C;
    if (scope >= limit)
        return 0x17;
    if (group->f404 == 0x100)
        return 0x15;
    range = (GroupRecord *)func_01EC8EA8((s32)group, group->f404);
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
        entry = func_01EC9A28(index);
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
            entry->f0C = group->f404;
            entry->f20 = value;
            entry->f03 = scope;
            entry->f02 = type;
            entry->f26 = last;
            entry->f14 = entry->f10 + size;
            entry->f18 = entry->f10;
            entry->f01 = tag;
            entry->f08 = target;
            entry->f04 = 0;
            entry->f28 = 0;
            entry->f1C = 0;
            if (target == -1)
                entry->f05 = 1;
            else
                entry->f05 = 0;
            *out = index;
            return 0;
        }
    } while (i < range->count);
    return 0x14;
}

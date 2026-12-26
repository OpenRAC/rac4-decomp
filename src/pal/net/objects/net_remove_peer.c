/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/network_ownership.h"
#include "net_transfer_record.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { u8 pad00[0xC]; s32 status, f10, f14; } Peer;
typedef struct { u8 pad00[0x10]; u32 first, count; } Range;
typedef struct {
    s32 id, state;
    u8 type, f9, mode, fB;
    s32 owner, target;
    u8 pad14[0x2C];
    s32 *peers;
} Item;
typedef struct {
    s32 kind;
    Group *group;
    u32 index;
    void *user;
} Change;
typedef struct {
    u8 pad00[0x10C];
    u32 limit;
    u8 pad110[0x38];
    void (*change)(Change *);
    void *user;
} Context;

extern s32 dme_get_client(s32 *table, u32 index);
extern s32 net_client_record_get(s32, u32);
extern s32 net_select_new_host(s32 *, u32, s32 *);
extern s32 net_object_get(u32);
extern s32 net_object_link(u32);
extern void *libc_memset(void *, s32, u32);
extern s32 net_object_free(s32);
extern void net_object_call_owner_handler(s32, s32, u32);
extern void dme_free_slot(s32 *);
extern void net_client_record_free(s32, s32);

/* Clear the departing peer and update ownership for the affected entries. */
void net_remove_peer(Group *group, u32 index)
{
    Change change;
    Event event;
    s32 current;
    s32 next = 0x100;
    Peer *peer;
    Range *range;
    Context *context;
    s32 i;
    Item *item;
    u32 j;
    NetStreamRecord *entry;

    if (!group || group != (Group *)net_context.session)
        return;
    peer = (Peer *)dme_get_client((s32 *)group, index);
    if (!peer)
        return;
    peer->status = 2;
    peer->f10 = 0;
    peer->f14 = 0;
    range = (Range *)net_client_record_get((s32)group, index);
    if (!range)
        return;
    net_get_host_index(&current, (NetGroupIndexContext *)group);
    next = current;
    if (index == current) {
        if (net_select_new_host((s32 *)group, index, &next))
            return;
        if (next == 0x100)
            return;
    }
    context = (Context *)net_object_context;
    if (context->change) {
        change.kind = 1;
        change.user = context->user;
        change.group = group;
        change.index = index;
        context->change(&change);
    }
    for (i = 0; i < net_context.f120; i++) {
        item = (Item *)net_object_get(i);
        if (!item || item->state != 2)
            continue;
        item->peers[index] = 0;
        if (item->target == index) {
            if (item->mode == 3 || item->mode == 4) {
                net_get_host_index(&item->target, (NetGroupIndexContext *)group);
                if (group->local == item->target)
                    net_object_link(i);
                if (item->owner == index) {
                    item->owner = -1;
                    if (!group->notify) {
                        net_object_call_owner_handler(item->owner, i, -2);
                    } else {
                        libc_memset(&event, 0, sizeof(event));
                        event.owner = item->owner;
                        event.context = group->context;
                        event.group = group;
                        event.index = i;
                        event.status = 4;
                        group->notify(&event);
                    }
                }
            } else {
                net_object_free(i);
            }
        } else if (item->owner == index) {
            item->owner = -1;
            if (group->local == item->target)
                net_object_link(i);
            if (!group->notify) {
                net_object_call_owner_handler(item->owner, i, -2);
            } else {
                libc_memset(&event, 0, sizeof(event));
                event.owner = item->owner;
                event.context = group->context;
                event.group = group;
                event.index = i;
                event.status = 4;
                group->notify(&event);
            }
        }
    }
    if (range->first < ((Context *)net_object_context)->limit) {
        for (j = 0; j < range->count; j++) {
            entry = func_01EC9A08(j + range->first);
            if (entry) {
                if (entry->f0 == 2 && entry->is_buffered)
                    dme_free_slot(&entry->f10);
                entry->f0 = 0;
            }
        }
    }
    net_client_record_free((s32)group, index);
}

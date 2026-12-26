/* cflags: @ee296 -O2 -G0 */
#include "pal/network_ownership.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern Table net_context_pal;
extern Record *net_object_get(s32);
extern void *libc_memset(void *, s32, u32);
extern s32 dme_route_message(Request *, Response *, s32);
extern s32 dme_client_byte(s32);
extern void net_object_call_owner_handler(s32, s32, u32);

/* Request ownership from a peer, or complete a local ownership change. */
s32 net_object_request_ownership(u32 index)
{
    Request req;
    Response response;
    Reply reply;
    Check check;
    Event accepted, rejected;
    u16 key;
    Group *group = net_context_pal.group;
    Record *record;
    s32 status;

    if (!group)
        return 8;
    record = net_object_get(index);
    if (!record)
        return 8;
    libc_memset(&req, 0, sizeof(req));
    req.flags = 0x50;
    req.group = net_context_pal.group;
    req.selection.limit = req.group->count;
    if (record->target != group->local) {
        if (record->owner != -1)
            goto unavailable;
        key = index;
        req.selection.index = record->target;
        req.command = 11;
        req.length = sizeof(key);
        req.data = &key;
        dme_route_message(&req, &response, 0);
        goto done;
    }
    if (record->owner != -1)
        goto unavailable;
    status = 1;
    if (group->check) {
        libc_memset(&check, 0, sizeof(check));
        check.group = group;
        check.owner = group->local;
        check.index = index;
        check.context = group->checkData;
        status = group->check(&check);
    }
    if (status == 1) {
        record->owner = group->local;
        if (!group->notify) {
            net_object_call_owner_handler(record->owner, index, -2);
        } else {
            libc_memset(&accepted, 0, sizeof(accepted));
            accepted.group = group;
            accepted.owner = record->owner;
            accepted.index = index;
            accepted.status = status;
            accepted.context = group->context;
            group->notify(&accepted);
        }
        reply.index = index;
        reply.peer = dme_client_byte(record->owner);
        reply.accepted = 1;
        req.selection.index = -1;
        req.command = 12;
        req.length = sizeof(reply);
        req.data = &reply;
        dme_route_message(&req, &response, 0);
    } else {
        if (!group->notify)
            return 11;
        libc_memset(&rejected, 0, sizeof(rejected));
        rejected.group = group;
        rejected.owner = record->owner;
        rejected.index = index;
        rejected.status = status;
        rejected.context = group->context;
        group->notify(&rejected);
    }
done:
    return 0;
unavailable:
    return 11;
}

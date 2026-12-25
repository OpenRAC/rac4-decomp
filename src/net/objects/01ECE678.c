/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/network_ownership.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern Table *net_object_context;
extern Record *func_01EC98E8(s32);
extern void *libc_memset(void *, s32, u32);
extern s32 dme_route_message(Request *, Response *, s32);
extern s32 dme_client_byte(s32);
extern void func_01EC9BA0(s32, s32, u32);
extern s32 func_01EC9858(s32);

/* Resolve an incoming ownership request, then send the decision to the group or requester. */
s32 func_01ECE678(Group *group, s32 unused, s32 peer, u16 *message)
{
    Request req;
    Response response;
    Reply reply;
    Check check;
    Event event;
    Record *record;
    u16 index;
    s32 status;

    if (group != net_object_context->group)
        return -1;
    index = *message;
    record = func_01EC98E8(index);
    if (!record)
        return -1;
    if (!group)
        return -1;
    libc_memset(&req, 0, sizeof(req));
    req.flags = 0x50;
    req.selection.limit = group->count;
    req.command = 12;
    req.length = sizeof(reply);
    req.data = &reply;
    req.group = group;
    if (record->target != group->local)
        goto done;
    if (record->owner == -1) {
        if (!group->check) {
            record->owner = peer;
            func_01EC9858(index);
            func_01EC9BA0(record->owner, index, -2);
            reply.peer = dme_client_byte(peer);
            reply.index = index;
            reply.accepted = 1;
            req.selection.index = -1;
            dme_route_message(&req, &response, 0);
            return 2;
        }
        libc_memset(&check, 0, sizeof(check));
        check.group = net_object_context->group;
        check.owner = peer;
        check.index = index;
        check.context = group->checkData;
        reply.peer = dme_client_byte(peer);
        reply.index = index;
        status = group->check(&check);
        if (status == 1) {
            record->owner = peer;
            func_01EC9858(index);
            if (!group->notify) {
                func_01EC9BA0(record->owner, index, -2);
            } else {
                libc_memset(&event, 0, sizeof(event));
                event.group = net_object_context->group;
                event.owner = record->owner;
                event.index = index;
                event.context = group->context;
                event.status = status;
                group->notify(&event);
            }
            reply.accepted = status;
            req.selection.index = -1;
            dme_route_message(&req, &response, 0);
        } else {
            reply.accepted = 2;
            req.selection.index = peer;
            dme_route_message(&req, &response, 0);
        }
    } else {
        reply.peer = dme_client_byte(peer);
        reply.index = index;
        reply.accepted = 3;
        req.selection.index = peer;
        dme_route_message(&req, &response, 0);
    }
done:
    return 2;
}

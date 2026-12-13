/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "pal/network_ownership.h"

extern Table D_001B7258;
extern Record *func_01EC98E8(s32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EA1270(Request *, Response *, s32);
extern s32 func_01EA4EE0(s32);
extern void func_01EC9BA0(s32, s32, u32);

/* Request ownership from a peer, or complete a local ownership change. */
s32 func_01ECACD8(u32 index)
{
    Request req;
    Response response;
    Reply reply;
    Check check;
    Event accepted, rejected;
    u16 key;
    Group *group = D_001B7258.group;
    Record *record;
    s32 status;

    if (!group)
        return 8;
    record = func_01EC98E8(index);
    if (!record)
        return 8;
    func_0011A518(&req, 0, sizeof(req));
    req.flags = 0x50;
    req.group = D_001B7258.group;
    req.selection.limit = req.group->count;
    if (record->target != group->local) {
        if (record->owner != -1)
            goto unavailable;
        key = index;
        req.selection.index = record->target;
        req.command = 11;
        req.length = sizeof(key);
        req.data = &key;
        func_01EA1270(&req, &response, 0);
        goto done;
    }
    if (record->owner != -1)
        goto unavailable;
    status = 1;
    if (group->check) {
        func_0011A518(&check, 0, sizeof(check));
        check.group = group;
        check.owner = group->local;
        check.index = index;
        check.context = group->checkData;
        status = group->check(&check);
    }
    if (status == 1) {
        record->owner = group->local;
        if (!group->notify) {
            func_01EC9BA0(record->owner, index, -2);
        } else {
            func_0011A518(&accepted, 0, sizeof(accepted));
            accepted.group = group;
            accepted.owner = record->owner;
            accepted.index = index;
            accepted.status = status;
            accepted.context = group->context;
            group->notify(&accepted);
        }
        reply.index = index;
        reply.peer = func_01EA4EE0(record->owner);
        reply.accepted = 1;
        req.selection.index = -1;
        req.command = 12;
        req.length = sizeof(reply);
        req.data = &reply;
        func_01EA1270(&req, &response, 0);
    } else {
        if (!group->notify)
            return 11;
        func_0011A518(&rejected, 0, sizeof(rejected));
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

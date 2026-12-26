/* cflags: @ee296 -O2 -G0 */
/* `net_object_release_ownership` only matches with `net_object_call_owner_handler` compiled in the same file. */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Group Group;
typedef struct { Group *group; s32 owner, index; void *context; } Check;
typedef struct { Group *group; s32 owner, index, status; void *context; } Event;
struct Group {
    u8 pad00[0x404];
    s32 local;
    u8 pad408[0x58];
    s32 count;
    u8 pad464[20];
    void (*notify)(Event *);
    void *context;
    s32 (*check)(Check *);
    void *checkData;
};
typedef struct { s32 index; u32 mask[8]; s32 first, limit; } Selection;
typedef struct {
    Group *group;
    u8 flags;
    u8 pad05[3];
    s32 command;
    Selection selection;
    s32 length;
    void *data;
} Request;
typedef struct { s32 status; Selection selection; } Response;
typedef struct { u8 pad00[12]; s32 owner, target; } Record;
typedef struct { u8 pad00[0x138]; Group *group; } Table;

extern Table net_context;
extern Record *net_object_get(s32);
extern s32 net_object_unlink(s32);
extern void *libc_memset(void *, s32, u32);
extern s32 net_object_send_changed_fields(Record *, s32, s32);
extern s32 dme_route_message(Request *, Response *, s32);

extern u8 *net_object_context;

typedef struct { char _p0[8]; u8 type_index; } Target;
typedef struct { char _p0[0xFC]; u32 max_fields; } Limits;
typedef void (*Handler)(s32, s32, u32);
extern Handler *net_object_owner_handlers;

/* Call the handler of a record's kind. */
void net_object_call_owner_handler(s32 a, s32 id, u32 code) {
    if (code < ((Limits *)net_object_context)->max_fields || code == (u32)-2 || code == (u32)-1) {
        Target *n = (Target *)net_object_get(id);
        if (n != 0) {
            Handler h = net_object_owner_handlers[n->type_index];
            if (h != 0) {
                h(a, id, code);
            }
        }
    }
}

/* Give up ownership of a record and tell the peers. */
s32 net_object_release_ownership(u32 index)
{
    Request req;
    Response response;
    Event event;
    u16 key;
    Group *group = net_context.group;
    Record *record;

    if (!group)
        return 8;
    record = net_object_get(index);
    if (!record)
        return 8;
    if (record->owner == group->local) {
        record->owner = -1;
        if (record->target != group->local)
            net_object_unlink(index);
        key = index;
        net_object_send_changed_fields(record, 0x50, 1);
        libc_memset(&req, 0, sizeof(req));
        req.flags = 0x50;
        req.group = net_context.group;
        req.selection.index = -1;
        req.selection.limit = req.group->count;
        req.command = 13;
        req.length = sizeof(key);
        req.data = &key;
        dme_route_message(&req, &response, 0);
        if (!group->notify) {
            net_object_call_owner_handler(record->owner, index, -2);
        } else {
            libc_memset(&event, 0, sizeof(event));
            event.group = net_context.group;
            event.owner = record->owner;
            event.index = index;
            event.status = 4;
            event.context = group->context;
            group->notify(&event);
        }
        return 0;
    }
    return 8;
}

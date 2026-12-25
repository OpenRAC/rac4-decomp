/* cflags: @ee296 -O2 -G0 */
/* func_01ECAF18 only matches with func_01EC9BA0 compiled in the same file. */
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
extern Record *func_01EC98E8(s32);
extern s32 func_01EC9858(s32);
extern void *libc_memset(void *, s32, u32);
extern s32 func_01ECB358(Record *, s32, s32);
extern s32 dme_route_message(Request *, Response *, s32);

extern u8 *net_object_context;

typedef struct { char _p0[8]; u8 f8; } Target;
typedef struct { char _p0[0xFC]; u32 fFC; } Limits;
typedef void (*Handler)(s32, s32, u32);
extern Handler *D_001B73B4;

/* Call the handler of a record's kind. */
void func_01EC9BA0(s32 a, s32 id, u32 code) {
    if (code < ((Limits *)net_object_context)->fFC || code == (u32)-2 || code == (u32)-1) {
        Target *n = (Target *)func_01EC98E8(id);
        if (n != 0) {
            Handler h = D_001B73B4[n->f8];
            if (h != 0) {
                h(a, id, code);
            }
        }
    }
}

/* Give up ownership of a record and tell the peers. */
s32 func_01ECAF18(u32 index)
{
    Request req;
    Response response;
    Event event;
    u16 key;
    Group *group = net_context.group;
    Record *record;

    if (!group)
        return 8;
    record = func_01EC98E8(index);
    if (!record)
        return 8;
    if (record->owner == group->local) {
        record->owner = -1;
        if (record->target != group->local)
            func_01EC9858(index);
        key = index;
        func_01ECB358(record, 0x50, 1);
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
            func_01EC9BA0(record->owner, index, -2);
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

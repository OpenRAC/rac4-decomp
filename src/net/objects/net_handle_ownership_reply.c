/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef enum { STATUS_NONE, STATUS_KNOWN } Status;

typedef struct {
    s32 source;
    Status status;
    s32 index;
    s32 operation;
    void *context;
} Change_1ECE8F8;

typedef struct {
    u8 pad00[0x404];
    s32 current;
    u8 pad408[0x70];
    void (*notify)(Change_1ECE8F8 *);
    void *context;
} Group_1ECE8F8;

typedef struct {
    u8 pad00[0xC];
    s32 status;
} Entry_1ECE8F8;

typedef struct {
    u8 pad00[0x138];
    s32 source;
} GroupState_1ECE8F8;

typedef struct {
    u8 status;
    u8 pad1;
    u16 index;
    u8 operation;
} Message_1ECE8F8;

extern GroupState_1ECE8F8 *net_object_context;
extern s32 net_object_get(u32);
extern s32 net_object_link(u32);
extern void net_object_call_owner_handler(s32, s32, u32);
extern void *libc_memset(void *, s32, u32);

/* Applies a status message to its entry and, when a listener is set, reports the change. */
s32 net_handle_ownership_reply(Group_1ECE8F8 *group, s32 unused, s32 flags, Message_1ECE8F8 *msg)
{
    Entry_1ECE8F8 *entry;
    Change_1ECE8F8 change;
    s32 status;

    if (!group->notify) {
        if (msg->operation == 1) {
            status = msg->status;
            entry = (Entry_1ECE8F8 *)net_object_get(msg->index);
            if (entry) {
                entry->status = status;
                if (status == group->current)
                    net_object_link(msg->index);
                net_object_call_owner_handler(entry->status, msg->index, (u32)-2);
            }
        }
    } else {
        if (msg->operation == 1) {
            entry = (Entry_1ECE8F8 *)net_object_get(msg->index);
            if (entry) {
                status = msg->status;
                entry->status = status;
                if (status == group->current)
                    net_object_link(msg->index);
            }
        }
        libc_memset(&change, 0, sizeof(change));
        change.source = net_object_context->source;
        change.status = msg->status;
        change.index = msg->index;
        change.operation = msg->operation;
        change.context = group->context;
        group->notify(&change);
    }
    return 6;
}

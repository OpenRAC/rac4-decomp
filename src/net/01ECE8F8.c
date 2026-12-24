/* cflags: @ee296 -O2 -G0 */
#include "common.h"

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

extern GroupState_1ECE8F8 *D_00167F38;
extern s32 func_01EC98E8(u32);
extern s32 func_01EC97D0(u32);
extern void func_01EC9BA0(s32, s32, u32);
extern void *func_0011A518(void *, s32, u32);

/* Applies a status message to its entry and, when a listener is set, reports the change. */
s32 func_01ECE8F8(Group_1ECE8F8 *group, s32 unused, s32 flags, Message_1ECE8F8 *msg)
{
    Entry_1ECE8F8 *entry;
    Change_1ECE8F8 change;
    s32 status;

    if (!group->notify) {
        if (msg->operation == 1) {
            status = msg->status;
            entry = (Entry_1ECE8F8 *)func_01EC98E8(msg->index);
            if (entry) {
                entry->status = status;
                if (status == group->current)
                    func_01EC97D0(msg->index);
                func_01EC9BA0(entry->status, msg->index, (u32)-2);
            }
        }
    } else {
        if (msg->operation == 1) {
            entry = (Entry_1ECE8F8 *)func_01EC98E8(msg->index);
            if (entry) {
                status = msg->status;
                entry->status = status;
                if (status == group->current)
                    func_01EC97D0(msg->index);
            }
        }
        func_0011A518(&change, 0, sizeof(change));
        change.source = D_00167F38->source;
        change.status = msg->status;
        change.index = msg->index;
        change.operation = msg->operation;
        change.context = group->context;
        group->notify(&change);
    }
    return 6;
}

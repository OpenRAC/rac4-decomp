/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "net_session.h"

typedef struct Group Group;

typedef struct {
    NetConfiguredAddressValue address;
    s32 value, status, f10, f14, f18, f1C;
    s32 active, f24, notified;
} Entry;

typedef struct {
    Group *group;
    u32 flags;
    s32 reserved;
    void *user;
} Ready;

typedef struct {
    Group *group;
    u32 index;
    u8 *name;
    s32 status, reserved;
    void *user;
} Notice;

typedef struct {
    Group *group;
    s32 state, result, reason;
    void *user;
} Completion;

struct Group {
    Entry *entries[256];
    s32 local;
    u32 index;
    u8 pad408[0x20];
    void (*complete)(Completion *);
    void *completionUser;
    u8 pad430[8];
    void (*notify)(Notice *);
    void *noticeUser;
    u8 pad440[8];
    void (*ready)(Ready *);
    void *readyUser;
    u32 flags;
    s32 state;
    s32 f458;
    s32 pending;
    s32 limit;
    s32 f464;
    s32 mode;
    u8 type;
    u8 pad46D[3];
    s32 handle;
    u8 pad474[0x34];
    s32 announced;
};

extern s32 func_01EA4810__pal(s32 *table, u32 index, s32 *out);
extern void *func_0011A518(void *, s32, u32);

typedef struct {
    u8 pad00[8];
    void (*reset)(Group *);
    s32 (*set)(Group *, s32);
    u8 pad10[8];
    s32 (*active)(Group *);
} Handler;

typedef struct { u8 pad00[0x84]; s32 value; } Config;
typedef struct { u8 pad00[0x3C]; void (*update)(s32, NetConfiguredAddressValue *); } Methods;
extern Config *D_00167F40;
extern Handler *D_00167F30;
extern Methods *D_00167F2C;
extern s32 func_01EA8BD0(NetAddressWords, NetAddressWords);
extern s32 func_01EA3B10(u8 *, s32);
extern s32 func_01EA20C0(s32 *, s32);

/* The session supplies a live group until the completion callback returns. */
void func_01EA23A8__pal(u8 *context, s32 state, s32 peer, s32 slot, s32 reason)
{
    NetConfiguredAddressValue other, local;
    Ready ready;
    Completion event;
    Entry *entry;
    s32 result = 0;
    s32 value;
    Group *group = (Group *)context;
    s32 code;
    Entry *p;

    if (state) {
        if (group && peer < group->limit) {
            entry = NULL;
            func_01EA4810__pal((s32 *)group, peer, (s32 *)&entry);
            value = 0;
            if (!entry)
                return;
            if (D_00167F40)
                value = D_00167F40->value;
            if (D_00167F30 && D_00167F30->active(group) && slot == 1) {
                if (D_00167F30->set(group, peer))
                    return;
            }
            p = entry;
            group->pending = slot - 1;
            group->index = peer;
            p->status = 2;
            p->f14 = 0;
            group->local = (s32)p;
            p->f10 = 0;
            group->state = 1;
            code = 0;
            result = 0;
            func_01EA02C8(&local);
            func_01EA0218(&other);
            if (func_01EA8BD0(local.value, other.value))
                D_00167F2C->update(group->handle, &D_001AF8F8.entries[0].f4);
            func_01EA02C8(&entry->address);
            state = group->mode;
            {
                Entry *current = entry;
                current->value = value;
                current->active = 1;
            }
            if (state == 4)
                func_01EA3B10(context, 1);
        } else {
            if (D_00167F30 && D_00167F30->active(group))
                D_00167F30->reset(group);
            if (group) {
                group->state = 3;
                group->index = 0x100;
                group->local = 0;
            }
            result = 1;
            code = peer >= group->limit ? 0x1C : 3;
        }
    } else {
        if (D_00167F30 && D_00167F30->active(group))
            D_00167F30->reset(group);
        if (group)
            group->state = 3;
        value = func_01EA20C0(&result, reason);
        code = 3;
        if (value)
            result = 1;
    }
    if (!group->pending && !(group->flags & 1) && !group->announced) {
        group->flags |= 1;
        group->announced = 1;
        if (group->ready) {
            func_0011A518(&ready, 0, sizeof(ready));
            ready.flags = group->flags;
            ready.user = group->readyUser;
            ready.group = group;
            ready.reserved = 0;
            group->ready(&ready);
        }
    }
    if (group->complete) {
        func_0011A518(&event, 0, sizeof(event));
        event.group = group;
        if (group)
            event.state = group->state;
        else
            event.state = 3;
        event.result = result;
        event.reason = code;
        event.user = group->completionUser;
        group->complete(&event);
        group->complete = NULL;
        group->completionUser = NULL;
    }
}

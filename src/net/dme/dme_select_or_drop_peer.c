/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "net_session.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Group Group;
typedef enum { PEER_NONE, PEER_WAITING, PEER_SELECTED } PeerStatus;

typedef struct {
    NetConfiguredAddressValue address;
    s32 value;
    PeerStatus status;
    void *f10;
    s32 f14, f18, f1C;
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
    Entry *local;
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
    void *transport_session;
    u8 pad478[0x30];
    s32 announced;
};

extern s32 dme_ensure_client(Group *group, u32 index, Entry **out);
extern void *libc_memset(void *, s32, u32);

typedef struct {
    u8 pad00[8];
    void (*reset)(Group *);
    u8 pad0C[0xC];
    s32 (*active)(Group *);
} Handler;

typedef struct {
    u8 pad00[0x10];
    s32 (*f10)(void *, s32, Entry *, s32 *);
} Methods;

extern Handler *dme_stream_api;
extern Methods *net_transport_api;

/* Drops or selects a peer and reports the change to the session's callbacks. */
void dme_select_or_drop_peer(Group *group, u32 id, s32 select, s32 slot, s32 result)
{
    Ready ready;
    Completion event;
    Entry *entry;
    Entry *p;
    void *handle;
    s32 code;

    entry = NULL;
    if (group == NULL) {
        return;
    }
    if (group->state == 1) {
        return;
    }
    if (select) {
        if (id >= 0x100) {
            return;
        }
        code = dme_ensure_client(group, id, &entry);
        if (code) {
            return;
        }
        if (entry == NULL) {
            return;
        }
        p = entry;
        group->index = id;
        p->status = PEER_SELECTED;
        group->pending = slot - 1;
        group->state = 1;
        entry->f10 = NULL;
        group->local = p;
        entry->f14 = 0;
        handle = group->transport_session;
        entry->active = 1;
        if (net_transport_api->f10(handle, 1, entry, &entry->value) != 0) {
            return;
        }
    } else {
        code = 3;
        group->index = 0x100;
        group->local = NULL;
        group->state = 3;
        if (dme_stream_api && dme_stream_api->active(group)) {
            dme_stream_api->reset(group);
        }
    }
    if (!group->pending && !(group->flags & 1) && !group->announced) {
        group->flags |= 1;
        group->announced = 1;
        if (group->ready) {
            libc_memset(&ready, 0, sizeof(ready));
            ready.flags = group->flags;
            ready.user = group->readyUser;
            ready.group = group;
            ready.reserved = 0;
            group->ready(&ready);
        }
    }
    if (group->complete) {
        libc_memset(&event, 0, sizeof(event));
        event.group = group;
        event.state = group->state;
        event.result = result;
        event.reason = code;
        event.user = group->completionUser;
        group->complete(&event);
        group->complete = NULL;
        group->completionUser = NULL;
    }
}

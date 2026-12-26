/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

/* The caller's callbacks, one kind each. */
typedef void (*Callback1C)(s32);
typedef void (*Callback20)(s32, s32);
typedef void (*Callback28)(void *);
typedef void (*Callback30)(void *, s32, s32);
typedef void (*Callback38)(void *, void *, s32);
typedef void (*Callback40)(s32, void *, s32);

typedef enum {
    MEMBER_OUT = 0,
    MEMBER_WAITING = 3,
    MEMBER_READY = 5
} MemberState;

typedef struct {
    u8 pad0[0xC];
    MemberState fC;
    s32 f10;
    s32 f14;
    u8 pad18[4];
    s32 f1C;
    s32 f20;
} Member;

typedef struct {
    u8 pad0[0x400];
    Member *f400;
    s32 f404;
    u8 pad408[0x4C];
    s32 f454;
    u8 pad458[4];
    s32 f45C;
    s32 f460;
    u8 pad464[4];
    s32 f468;
    u8 pad46C[0xC];
    Callback38 f478;
    void *f47C;
    Callback40 f480;
    void *f484;
} Group;

typedef struct {
    s32 f0;
    Group *f4;
    char f8[12];
    u32 f14;
    u32 f18;
    Callback1C f1C;
    Callback20 f20;
    void *f24;
    Callback28 f28;
    void *f2C;
    Callback30 f30;
    void *f34;
    Callback38 f38;
    void *f3C;
    Callback40 f40;
    void *f44;
} Settings;

typedef struct {
    u8 pad0[8];
    s32 first_object_id;
    s32 object_count;
    s32 f10;
    s32 f14;
    char name[12];
} Range;

typedef struct {
    u8 pad0[4];
    s32 size;
    s32 count;
} Field;

typedef struct {
    u32 f0;
    s32 field_count;
    u8 pad8[0x20];
    Field **fields;
    s32 *f2C;
} Layout;

typedef struct {
    u8 pad0[0xF8];
    u32 fF8;
    u8 padFC[4];
    s32 f100;
    u8 pad104[8];
    s32 f10C;
    u8 pad110[0x10];
    s32 f120;
    s32 f124;
    u8 pad128[0xC];
    s32 f134;
    Group *f138;
    Callback1C f13C;
    Callback20 f140;
    void *f144;
    Callback28 f148;
    void *f14C;
    Callback30 f150;
    void *f154;
    u8 pad158[0x14];
    Layout *f16C;
} Table;

typedef struct {
    u8 pad0[4];
    s32 slot_state;
    u8 pad8[0xC];
    char name[1];
} Object;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Message;

/* The head of an object that is sent to another member; the object's fields follow it in the send buffer. */
typedef struct {
    u8 sender;
    u8 layout;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u16 object_id;
    u16 f8;
    u8 padA[2];
    s32 fC;
    s32 value;
    char name[16];
} Head;

typedef struct {
    Head head;
    u8 data[0x200];
} ObjectMessage;

typedef struct {
    s32 f0;
    s32 mask[9];
    s32 slot_count;
} Targets;

typedef struct {
    Group *connection;
    u8 f4;
    u8 pad5[3];
    s32 message_type;
    Targets targets;
    s32 payload_size;
    void *payload;
} Request;

typedef struct {
    s32 f0[12];
} Response;

extern Table *net_object_context;
extern Table net_context;
extern s32 *dme_runtime;
extern u8 net_object_create_message_buffer[];
extern s32 net_object_list_reset(void);
extern Range *net_client_record_get(Group *, s32);
extern Object *net_object_get(s32);
extern s32 libc_strcmp(const char *, const char *);
extern char *libc_strcpy(char *, const char *);
extern void *libc_memcpy(void *, const void *, u32);
extern Range *net_client_record_alloc(Group *, u32);
extern Member *dme_get_client(Group *, u32);
extern char *libc_strncpy(char *, const char *, s32);
extern s32 dme_client_byte(s32);
extern void *libc_memset(void *, s32, u32);
extern s32 dme_get_connected_recipients(Group *, Targets *);
extern s32 dme_mask_test(s32 *, s32, s32 *);
extern s32 dme_route_message(Request *, Response *, s32);
extern s32 net_set_host_index(Group *, s32);
extern void func_01EA3B10(Group *, s32);
extern void net_reset_peer_record(Group *, s32);

/* Looks among the objects that a member owns for the one with this name. Returns its number, or -1. */
s32 net_object_find_by_name(const char *name, Group *group, s32 owner) {
    Range *range;
    s32 i;

    if (name != 0) {
        range = net_client_record_get(group, owner);
        if (range != 0) {
            for (i = 0; i < range->object_count; i++) {
                s32 id = i + range->first_object_id;
                Object *object = net_object_get(id);

                if (object != 0 && object->slot_state == 2 && libc_strcmp(object->name, name) == 0) {
                    return id;
                }
            }
        }
    }
    return -1;
}

/* Finds the first object of this member that is not in state 2. Returns its number, or -1. */
s32 net_object_find_free_id(void) {
    Group *group = net_context.f138;
    Range *range;
    s32 i;

    if (group == 0) {
        return -1;
    }
    range = net_client_record_get(group, group->f404);
    if (range == 0) {
        return -1;
    }
    for (i = 0; i < range->object_count; i++) {
        s32 id = i + range->first_object_id;
        Object *object = net_object_get(id);

        if (object != 0 && object->slot_state != 2) {
            return id;
        }
    }
    return -1;
}

s32 net_start(Settings *settings);

/* Starts the shared objects with these settings and keeps the state and the error number in the caller's status. */
s32 net_start_with_status(Settings *settings, s32 *status) {
    if (status == 0) {
        return 0x17;
    }
    status[1] = 0x1E;
    status[0] = 1;
    if (settings == 0) {
        status[1] = 0x17;
        return 0x17;
    }
    if (settings->f0 == 0) {
        status[1] = 0x26;
        return 0x26;
    }
    return status[1] = net_start(settings);
}

/* Starts the shared objects of a group with the caller's settings: takes them over, reserves this member's range,
 * tells the other members and, when nobody has to answer, finishes at once. Returns 0 or an error number. */
s32 net_start(Settings *settings) {
    Message message;
    Request request;
    Response response;
    s32 failed;
    Group *group;
    Range *range;
    Member *member;
    s32 own, count, i, error;

    if (settings == 0) {
        return 0x17;
    }
    if (settings->f0 == 0) {
        return 0x26;
    }
    group = settings->f4;
    if (group == 0) {
        return 0x17;
    }
    if (settings->f14 >= 0x100) {
        return 0x17;
    }
    if (settings->f18 >= 0x100) {
        return 0x17;
    }
    if (settings->f20 == 0) {
        return 0x17;
    }
    if (net_context.f138 != 0) {
        return 0x10;
    }
    if (group->f468 == 4) {
        return 0xF;
    }
    if (group->f454 != 1) {
        return 0x17;
    }
    net_context.f144 = settings->f24;
    net_object_context->f148 = settings->f28;
    net_object_context->f14C = settings->f2C;
    net_object_context->f150 = settings->f30;
    net_object_context->f154 = settings->f34;
    group->f478 = settings->f38;
    group->f47C = settings->f3C;
    group->f480 = settings->f40;
    group->f484 = settings->f44;
    net_object_context->f13C = settings->f1C;
    net_context.f140 = settings->f20;
    net_object_context->f120 = 0;
    net_object_context->f138 = group;
    net_object_context->f134 = 0;
    net_object_list_reset();
    range = net_client_record_alloc(group, group->f404);
    if (range == 0) {
        return 0x16;
    }
    own = group->f404;
    if (own == 0x100) {
        return 8;
    }
    member = group->f400;
    if (member == 0) {
        return 0x17;
    }
    member->fC = MEMBER_WAITING;
    for (i = 0; i < group->f460; i++) {
        member = dme_get_client(group, i);
        if (member != 0 && member->f20 != 0 && i != own) {
            member->fC = MEMBER_OUT;
        }
    }
    range->first_object_id = net_object_context->f100;
    range->object_count = (u16)settings->f14;
    range->f10 = net_object_context->f10C;
    range->f14 = (u16)settings->f18;
    libc_strncpy(range->name, settings->f8, 11);
    range->name[11] = 0;
    member = group->f400;
    if (member == 0) {
        return 0x17;
    }
    member->f10 = settings->f14;
    member->f14 = settings->f18;
    message.f0 = 3;
    message.f1 = dme_client_byte(group->f404);
    message.f2 = settings->f14;
    message.f3 = settings->f18;
    count = 0;
    libc_memset(&request, 0, sizeof(request));
    request.connection = group;
    request.f4 = 0x50;
    dme_get_connected_recipients(group, &request.targets);
    request.message_type = 0x15;
    request.payload_size = 4;
    request.payload = &message;
    for (i = 0; i < request.targets.slot_count; i++) {
        dme_mask_test(request.targets.mask, i, &failed);
        if (failed != 0) {
            count++;
        }
    }
    if (count != 0) {
        dme_route_message(&request, &response, 0);
    }
    member = group->f400;
    if (member == 0) {
        return 0x17;
    }
    if ((count | group->f45C) == 0) {
        member->fC = MEMBER_READY;
        member->f1C = 1;
        error = net_set_host_index(group, own);
        if (error != 0) {
            return error;
        }
        range->first_object_id = 0;
        range->f10 = 0;
        net_object_context->f124 = 1;
        func_01EA3B10(group, 1);
        net_reset_peer_record(group, own);
    }
    return 0;
}

/* Sends a new object to the member that is to own it: the head with its name and type, then each of its fields. If that member has an object of
 * this name already, only its number is given back. Returns 0 or an error number. */
s32 net_object_create_remote(s32 *out, s32 mode, s32 flagA, s32 delay, s32 flag9, s32 value, s32 flagB, const u8 *src, const char *name, u32 type, u32 owner) {
    ObjectMessage message;
    Request request;
    Response response;
    Layout *layout;
    s32 size, length, i, id;

    if (out == 0) {
        return 0x17;
    }
    if (src == 0) {
        return 0x17;
    }
    if (name == 0) {
        return 0x17;
    }
    if (type >= net_object_context->fF8) {
        return 0x17;
    }
    if (owner >= 0x100) {
        return 0x17;
    }
    if (net_context.f138 == 0) {
        return 0x17;
    }
    id = net_object_find_by_name(name, net_context.f138, owner);
    *out = id;
    if (id != -1) {
        return 0;
    }
    layout = &net_context.f16C[type];
    libc_strcpy(message.head.name, name);
    message.head.object_id = id;
    message.head.sender = dme_client_byte(owner);
    message.head.layout = type;
    message.head.f2 = flag9;
    message.head.f4 = flagA;
    message.head.f3 = flagB;
    message.head.f8 = 0;
    message.head.fC = dme_runtime[4] + delay;
    message.head.value = value;
    size = sizeof(Head);
    libc_memcpy(net_object_create_message_buffer, &message, sizeof(Head));
    for (i = 0; i < layout->field_count; i++) {
        length = layout->fields[i]->size * layout->fields[i]->count;
        libc_memcpy(net_object_create_message_buffer + size, src + layout->f2C[i], length);
        size += length;
    }
    libc_memset(&request, 0, sizeof(request));
    request.f4 = 0x50;
    request.targets.f0 = owner;
    request.connection = net_context.f138;
    request.targets.slot_count = request.connection->f460;
    request.message_type = 4;
    request.payload = net_object_create_message_buffer;
    request.payload_size = size;
    dme_route_message(&request, &response, 0);
    return 0;
}

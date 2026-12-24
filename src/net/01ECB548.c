/* cflags: @ee296 -O2 -G0 */
#include "common.h"

struct User;

typedef struct { s32 index; u32 mask[8]; s32 first, limit; } Selection;

typedef struct {
    u8 pad00[0x404];
    s32 local;
    u8 pad408[0x58];
    s32 count;
} Group;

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

typedef struct {
    Selection selection;
    s32 message;
    u8 pad30[0x28];
    s32 f58;
    struct User *context;
} Choice;

typedef struct { void (*choose)(Choice *); struct User *context; } Chooser;
typedef struct { s32 f0, size, count; } Field;

typedef struct {
    s32 size;
    s32 count;
    u8 pad08[0x20];
    Field **fields;
    s32 *offsets;
} Layout;

typedef struct {
    u8 pad000[0x138];
    Group *group;
    u8 pad13C[0x28];
    Chooser *choosers;
    u8 pad168[4];
    Layout *layouts;
} Table;

typedef struct {
    s32 id;
    s32 f4;
    u8 layout;
    u8 chooser;
    u8 fA;
    u8 fB;
    s32 owner;
    s32 sender;
    char name[16];
    u8 *data;
    u8 *copy;
    u8 pad2C[8];
    s32 f34;
    s32 f38;
    s32 sentAll;
    s32 *sent;
    s32 *fieldSent;
} Message;

typedef struct {
    u8 sender;
    u8 layout;
    u8 chooser;
    u8 f3;
    u8 f4;
    u16 owner;
    u16 id;
    s32 fC;
    s32 f10;
    char name[16];
} Header;

typedef struct { u8 pad00[0x10]; s32 now; } Clock;

extern Table D_001B7258;
extern u8 D_001B6E58[];
extern Clock *D_00167EFC;
extern void *func_0011A370(void *, const void *, u32);
extern void *func_0011A518(void *, s32, u32);
extern char *func_0011A9EC(char *, const char *);
extern s32 func_01E9FF68(u32 *, s32, s32 *);
extern s32 func_01EA0110(Group *, Selection *);
extern s32 func_01EA1270(Request *, Response *, s32);
extern s32 func_01EA4EE0(s32);

/* Sends a message to one peer, to all or to a chosen set: packs its header and as many fields as fit into one buffer,
 * hands it to the group and stamps the peers and fields that were sent. */
s32 func_01ECB548(s32 target, Message *message, s32 keep) {
    Header header;
    Request request;
    Response response;
    Choice choice;
    s32 on;
    Group *group;
    Layout *layout;
    Field *field = 0; /* FAKEMATCH: a dead store; one more set makes both copies of the loop's exit test share one register (global-alloc). */
    s32 used;
    s32 left;
    s32 size;
    s32 status;
    s32 i;
    s32 k;
    s32 n;

    if (message == 0) {
        return 0x17;
    }
    group = D_001B7258.group;
    if (group == 0) {
        return 8;
    }
    if (message->chooser != 0 && keep == 0) {
        func_0011A518(&choice, 0, sizeof(choice));
        func_01EA0110(D_001B7258.group, &choice.selection);
        choice.selection.index = target;
        choice.message = message->id;
        choice.f58 = 0;
        choice.context = D_001B7258.choosers[message->chooser].context;
        D_001B7258.choosers[message->chooser].choose(&choice);
        request.selection = choice.selection;
    }
    layout = &D_001B7258.layouts[message->layout];
    if (layout == 0) {
        return 10;
    }
    if (message->owner != -1 && message->owner != group->local) {
        return 8;
    }
    used = sizeof(header);
    header.sender = func_01EA4EE0(message->sender);
    header.owner = message->owner;
    header.id = message->id;
    header.layout = message->layout;
    header.chooser = message->chooser;
    header.f4 = message->fA;
    header.f3 = message->fB;
    header.fC = message->f34;
    header.f10 = message->f38;
    func_0011A9EC(header.name, message->name);
    func_0011A370(D_001B6E58, &header, sizeof(header));
    for (i = 0; i < layout->count; i++) {
        field = layout->fields[i];
        if (field == 0) {
            return 10;
        }
        size = field->size * field->count;
        left = 0x1FE - used;
        if (size > left) {
            break;
        }
        func_0011A370(D_001B6E58 + used, message->data + layout->offsets[i], size);
        used += size;
        message->fieldSent[i] = D_00167EFC->now;
    }
    func_0011A518(&request, 0, sizeof(request));
    request.flags = 0x50;
    request.group = group;
    request.selection.index = target;
    request.selection.limit = group->count;
    request.command = 4;
    request.length = used;
    request.data = D_001B6E58;
    status = func_01EA1270(&request, &response, 0);
    if (request.selection.index == -1) {
        for (k = 0; k < group->count; k++) {
            message->sent[k] = D_00167EFC->now;
        }
        message->sentAll = D_00167EFC->now;
        func_0011A370(message->copy, message->data, layout->size);
    } else if (request.selection.index == 0x100) {
        if (status == 0) {
            for (n = 0; n < request.selection.limit; n++) {
                on = 0;
                func_01E9FF68(request.selection.mask, n, &on);
                if (on != 0) {
                    message->sent[n] = D_00167EFC->now;
                }
            }
        }
    } else {
        if (status == 0) {
            message->sent[target] = D_00167EFC->now;
        }
    }
    return 0;
}

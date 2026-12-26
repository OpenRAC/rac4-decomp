/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x460];
    s32 count;
} Group;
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
typedef struct { u32 words[8]; s32 start, end; } Mask;
typedef struct {
    Selection selection;
    s32 id;
    Mask fields;
    s32 kind;
    void *context;
} Choice;
typedef struct { void (*choose)(Choice *); void * context; } Chooser;
typedef struct {
    u8 type;
    u8 chooser;
    u8 pad02[0x22];
    s32 upper, lower;
} State;
typedef struct {
    s32 id;
    s32 pad04;
    State state;
} Record;
typedef struct {
    u8 pad00[0x138];
    Group *group;
    u8 pad13C[0x28];
    Chooser *choosers;
} Table;
typedef struct { u8 type, count; u16 id; } Header;

extern u8 net_object_changed_fields_buffer[];
extern Table net_context;
extern void *libc_memset(void *, s32, u32);
extern u8 net_object_pack_changed_fields(State *, u32, u8, Mask *, u8 *, u8 *, u32 *);
extern s32 dme_get_recipients_in_state_4_or_5(Group *, Selection *);
extern s32 dme_route_message(Request *, Response *, s32);

/* Sends the changed fields of a record to the peers its chooser picks, or to all of them. */
s64 net_object_send_changed_fields(Record *record, u8 flags, u8 force)
{
    Header header;
    Request req;
    Response response;
    Choice choice;
    u32 length = 0;
    s32 count;
    u8 *buffer;

    if (!record)
        return 23;
    buffer = net_object_changed_fields_buffer;
    libc_memset(&req, 0, sizeof(req));
    libc_memset(&choice, 0, sizeof(choice));
    *(s32 *)&header = 0;
    length = 4;
    header.id = record->id;
    header.type = record->state.type;
    count = net_object_pack_changed_fields(&record->state, record->id, force, &choice.fields, &req.flags, buffer + 4, &length);
    header.count = count;
    *(s32 *)buffer = *(s32 *)&header;
    req.flags |= flags;
    req.group = net_context.group;
    req.selection.limit = req.group->count;
    req.command = 3;
    req.length = length;
    req.data = buffer;
    record->state.lower = 0;
    record->state.upper = 0;
    if (!count)
        return 0;
    if (record->state.chooser) {
        dme_get_recipients_in_state_4_or_5(req.group, &choice.selection);
        choice.selection.index = -1;
        choice.id = record->id;
        choice.kind = 1;
        choice.context = net_context.choosers[record->state.chooser].context;
        net_context.choosers[record->state.chooser].choose(&choice);
        req.selection = choice.selection;
    } else {
        req.selection.index = -1;
    }
    return dme_route_message(&req, &response, 0);
}

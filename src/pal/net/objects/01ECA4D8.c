/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct { u8 pad00[0x460]; s32 count; } Group;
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
typedef struct { s32 id, size, count; } Field;
typedef struct {
    s32 id, count;
    u8 pad08[32];
    Field **fields;
    u32 *offsets;
} Layout;
typedef struct {
    u8 pad00[0x138];
    Group *group;
    u8 pad13C[48];
    Layout *layouts;
} Registry;
typedef struct { u8 pad00[0xF8]; u32 count; } Limits;
typedef struct { u8 pad00[0x10]; u32 clock; } Owner;
typedef struct {
    u8 peer, type, flags, mode, kind;
    u16 index, code;
    u32 time, context;
    char name[16];
} Header;
extern Limits *D_00167FB8__pal;
extern Owner *D_00167F7C__pal;
extern Registry D_001B72D8__pal;
extern u8 D_001B6AD8__pal[];
extern s32 func_01EC9F18(const char *, Group *, s32) __attribute__((pure));
extern char *libc_strcpy(char *, const char *);
extern s32 dme_client_byte(s32);
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern s32 dme_route_message(Request *, Response *, s32);

/* Look up a named record and submit its field data when the group has no entry. */
s32 func_01ECA4D8__pal(s32 *out, s32 unused, s32 kind, s32 delay, s32 flags, s32 context,
                 s32 mode, u8 *data, const char *name, u32 type, u32 peer)
{
    struct { Header header; u8 payload[512]; } record;
    Request request;
    Response response;
    Layout *layout;
    s32 index, offset, i;

    if (!out)
        return 23;
    if (!data)
        return 23;
    if (!name)
        return 23;
    if (type >= D_00167FB8__pal->count)
        return 23;
    if (peer >= 256)
        return 23;
    if (!D_001B72D8__pal.group)
        return 23;
    index = func_01EC9F18(name, D_001B72D8__pal.group, peer);
    *out = index;
    if (index != -1)
        return 0;
    layout = &D_001B72D8__pal.layouts[type];
    libc_strcpy(record.header.name, name);
    record.header.index = index;
    record.header.peer = dme_client_byte(peer);
    record.header.type = type;
    record.header.flags = flags;
    record.header.kind = kind;
    record.header.mode = mode;
    record.header.code = 0;
    record.header.time = D_00167F7C__pal->clock + delay;
    record.header.context = context;
    libc_memcpy(D_001B6AD8__pal, &record, sizeof(Header));
    offset = sizeof(Header);
    for (i = 0; i < layout->count; ++i) {
        Field *field = layout->fields[i];
        s32 size = field->size * field->count;
        libc_memcpy(D_001B6AD8__pal + offset, data + layout->offsets[i], size);
        offset += size;
    }
    libc_memset(&request, 0, sizeof(request));
    request.flags = 0x50;
    request.selection.index = peer;
    request.group = D_001B72D8__pal.group;
    request.selection.limit = request.group->count;
    request.command = 4;
    request.length = offset;
    request.data = D_001B6AD8__pal;
    dme_route_message(&request, &response, 0);
    return 0;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct FieldRef FieldRef;
typedef struct FieldDefinition {
    u16 id;
    u8 pad2[2];
    s32 type;
    s32 check_arg;
    s32 (*fC)(s32, s32);
    u32 size;
    s32 (*serialize)(s32, s32, s32);
    s32 element_count;
} FieldDefinition;
struct FieldRef {
    FieldDefinition *definition;
    s32 value;
};
typedef struct FieldSchema {
    u8 pad0[8];
    FieldDefinition **definitions;
} FieldSchema;
typedef struct FieldCursor {
    s32 stream;
    FieldSchema *schema;
    u8 pad8[4];
    u32 pending_mask;
} FieldCursor;

extern s32 net_field_cursor_next_id(void *);
extern void (*D_00199030[])(FieldRef *);

/* Runs the request's per-block callbacks cnt times, stepping the block offset by step; 1 when all succeed. */
static inline s32 func_01ED8790_run(FieldRef *req, FieldCursor *obj) {
    FieldRef loc;
    s32 i;
    s32 cnt;
    s32 w;
    u32 step;

    w = obj->stream;
    cnt = req->definition->element_count;
    step = req->definition->size;
    if (cnt >= 2) {
        step = step / cnt;
    }
    loc = *req;
    for (i = 0; i < cnt; i++) {
        if (req->definition->serialize(2, w, loc.value) == 0) {
            return 0;
        }
        if (req->definition->fC(req->value, req->definition->check_arg) == 0) {
            D_00199030[0](req);
            return 0;
        }
        loc.value += step;
    }
    return 1;
}

/* Looks up the object's current entry, checks the size against it, runs its callbacks and clears its bit. */
s32 net_field_cursor_read(FieldCursor *cursor, s32 buffer, u32 size) {
    FieldRef req;
    FieldSchema *table;
    s32 id;

    req.value = buffer;
    if (buffer == 0) {
        return -0x15;
    }
    if (size == 0) {
        return -0x15;
    }
    if (cursor == NULL) {
        return -0x15;
    }
    table = cursor->schema;
    if (table == NULL) {
        return -0x15;
    }
    id = net_field_cursor_next_id(cursor);
    if (id == 0xFFFF) {
        return -0xC;
    }
    req.definition = table->definitions[id];
    if (req.definition->type == 0xB) {
        if (size < req.definition->size) {
            return -0x15;
        }
    } else if (req.definition->size != size) {
        return -0x15;
    }
    if (func_01ED8790_run(&req, cursor) == 0) {
        return -0x15;
    }
    cursor->pending_mask &= ~(1 << req.definition->id);
    return 0;
}

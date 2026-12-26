/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct FieldDefinition {
    u16 id;
    u8 pad2[0x8 - 0x2];
    s32 check_arg;
    u8 padC[0x10 - 0xC];
    s32 size;
    s32 serialize;
} FieldDefinition;

typedef struct FieldSchema {
    s32 context;
    s16 definition_count;
    s32 definitions;
    s32 field_mask;
} FieldSchema;

extern s32 dme_heap_alloc(void *, s32);

/* Builds a 16-byte field table header from a list of definitions; each must be non-null, have
   its index as id and three non-zero members. Returns null otherwise. */
FieldSchema *net_schema_create(s32 context, FieldDefinition **defs, u32 list_size) {
    FieldSchema *p;
    u32 n;
    u16 count;
    u16 i;
    s32 mask;
    FieldDefinition *e;

    mask = 0;
    n = list_size >> 2;
    count = n;
    if (defs == NULL) {
        return NULL;
    }
    if (count == 0) {
        return NULL;
    }
    for (i = 0; i < count; i++) {
        e = defs[i];
        if (e == NULL) {
            return NULL;
        }
        if (e->id != i) {
            return NULL;
        }
        if (e->serialize == 0) {
            return NULL;
        }
        if (e->size == 0) {
            return NULL;
        }
        if (e->check_arg == 0) {
            return NULL;
        }
        mask |= 1 << i;
    }
    dme_heap_alloc(&p, 0x10);
    p->context = context;
    p->definitions = (s32)defs;
    p->definition_count = n;
    p->field_mask = mask;
    return p;
}

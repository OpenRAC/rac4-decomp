/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct __attribute__((packed)) {
    u16 e0;
    u16 e2;
    u16 e4;
    u16 e6;
} Rec8;

typedef struct {
    s32 f0;
    s32 type;
    s32 f8;
    s32 fC;
    s32 size;
} FieldDefinition;

typedef struct {
    s32 f0;
    s32 f4;
    FieldDefinition **definitions;
} FieldSchema;

typedef struct {
    Rec8 *entries;
    u16 f4;
    u16 count;
} RecordList;

typedef struct {
    FieldSchema *f0;
    s32 f4;
    u16 f8;
    u16 fA;
    Rec8 fC[1];
} Type4;

extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *arg0);
extern void func_01EDA950();
extern s32 net_record_ids_mask(RecordList *arg0);

/* Builds a block of list's records headed by schema, or frees it and returns NULL when a record does not match the table. */
Type4 *net_record_create(FieldSchema *schema, RecordList *list) {
    Rec8 rec;
    Type4 *block;
    u32 idx;
    s32 i;
    s32 bad;

    bad = 0;
    block = 0;
    if (schema == 0) {
        return 0;
    }
    if (list == 0) {
        return 0;
    }
    dme_heap_calloc((s32 *)&block, list->count * 8 + 0xC);
    if (block == 0) {
        return 0;
    }
    block->f8 = list->count;
    block->fA = list->f4 + 8;
    block->f0 = schema;
    for (i = 0; i < list->count; i++) {
        rec = list->entries[i];
        idx = rec.e0;
        if (rec.e4 != schema->definitions[idx]->size) {
            bad = 1;
            break;
        }
        if (schema->definitions[idx]->type != rec.e2) {
            bad = 1;
            func_01EDA950(rec.e2);
            func_01EDA950(schema->definitions[idx]->type);
            break;
        }
        block->fC[i] = rec;
    }
done:
    block->f4 = net_record_ids_mask(list);
    if (bad != 0 && block != 0) {
        dme_heap_free((s32 *)&block);
        block = 0;
    }
    return block;
}

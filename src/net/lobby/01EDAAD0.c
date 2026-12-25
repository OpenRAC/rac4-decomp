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
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type3;

typedef struct {
    s32 f0;
    s32 f4;
    Type3 **f8;
} Type2;

typedef struct {
    Rec8 *f0;
    u16 f4;
    u16 f6;
} Type1;

typedef struct {
    Type2 *f0;
    s32 f4;
    u16 f8;
    u16 fA;
    Rec8 fC[1];
} Type4;

extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *arg0);
extern void func_01EDA950();
extern s32 func_01EDA990(Type1 *arg0);

/* Builds a block of list's records headed by schema, or frees it and returns NULL when a record does not match the table. */
Type4 *func_01EDAAD0(Type2 *schema, Type1 *list) {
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
    dme_heap_calloc((s32 *)&block, list->f6 * 8 + 0xC);
    if (block == 0) {
        return 0;
    }
    block->f8 = list->f6;
    block->fA = list->f4 + 8;
    block->f0 = schema;
    for (i = 0; i < list->f6; i++) {
        rec = list->f0[i];
        idx = rec.e0;
        if (rec.e4 != schema->f8[idx]->f10) {
            bad = 1;
            break;
        }
        if (schema->f8[idx]->f4 != rec.e2) {
            bad = 1;
            func_01EDA950(rec.e2);
            func_01EDA950(schema->f8[idx]->f4);
            break;
        }
        block->fC[i] = rec;
    }
done:
    block->f4 = func_01EDA990(list);
    if (bad != 0 && block != 0) {
        dme_heap_free((s32 *)&block);
        block = 0;
    }
    return block;
}

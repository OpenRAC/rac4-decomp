#include "common.h"

typedef struct {
    u8 pad00[8];
    u32 count;
} List;

typedef struct {
    u32 flags;
    s32 key[3];
    s32 value;
    s32 f14;
} Row;

typedef struct {
    u8 pad00[0x98];
    s32 value;
} Source;

typedef struct {
    u8 pad00[4];
    s32 state;
    List *list;
    u32 last;
} Context;

extern s32 func_0011D9A8(void *, const char *, ...);
extern Row *func_L00_007756B0(List *, u32);
extern Row *func_L00_00775648(List *);
extern void func_L00_007750B0(Row *, Source *);
extern void func_L00_00775680(List *, Row *);
extern const char D_L00_004C1790[];

/* The number of rows in a list. */
static __inline__ u32 count_of(List *list) {
    return list->count;
}

/* Reads the three numbers of the source's text. Returns whether all were there. */
static __inline__ s32 parse(Source *source, s32 *key) {
    return func_0011D9A8(source, D_L00_004C1790, &key[0], &key[1], &key[2]) == 3;
}

/* Updates the row that matches the three numbers in the source's text, adding one if none does, or, with no source,
   retires all marked rows. */
void func_L00_007763B8(s32 unused, Source *source, s32 unused2, Context *context) {
    u32 i;
    u32 j;
    s32 found;
    Row *row;
    Row *added;
    s32 key[3];

    if (source != 0) {
        if (parse(source, key)) {
            found = 0;
            for (i = 0; !found && i < count_of(context->list); i++) {
                row = func_L00_007756B0(context->list, i);
                if (row != 0 && row->flags != 0 && row->key[0] == key[0] && row->key[1] == key[1] && row->key[2] == key[2]) {
                    if (row->value != source->value) {
                        row->value = source->value;
                        row->flags |= 2;
                    }
                    row->f14 = 0;
                    found = 1;
                }
            }
            if (!found) {
                added = func_L00_00775648(context->list);
                if (added != 0) {
                    func_L00_007750B0(added, source);
                }
            }
        }
    } else {
        for (j = 0; j < count_of(context->list); j++) {
            Row *entry = func_L00_007756B0(context->list, j);

            if (entry != 0 && entry->flags != 0 && entry->f14 != 0) {
                func_L00_00775680(context->list, entry);
            }
        }
        context->state = 6;
        context->last = 0xFFFFFFFFU;
    }
}

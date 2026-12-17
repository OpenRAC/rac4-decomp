#include "common.h"

typedef struct {
    u16 kind, pad;
    int value;
} Entry;
typedef struct {
    u8 pad[0x3024];
    int count;
    Entry *items;
} Table;
extern u8 *D_002215D8;
int func_0048F600(u16 index) {
    Table *t = (Table *)D_002215D8;
    Entry *e;
    if (!t || t->count < index)
        return -1;
    e = (Entry *)((u32)(index * sizeof(Entry)) + (u32)t->items);
    if (e->kind != 0x100)
        return -1;
    return e->value;
}

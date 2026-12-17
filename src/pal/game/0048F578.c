#include "common.h"

typedef struct {
    u16 type;
    u8 pad[10];
    s32 index;
    u8 rest[16];
} Entry;
typedef struct {
    u8 pad[0x3014];
    s32 count;
    Entry *entries;
} Table;
extern u8 *D_002215D8;
s32 func_0048F578(u16 id) {
    Table *t = (Table *)D_002215D8;
    Entry *e;
    if (!t || t->count < id)
        return -1;
    e = &t->entries[id];
    if (e->type != 5)
        return -1;
    return e->index;
}

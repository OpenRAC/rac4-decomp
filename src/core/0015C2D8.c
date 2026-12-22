#include "common.h"

typedef struct {
    s32 kind;
    s32 f4;
    s32 id;
} Event;

typedef struct {
    s32 id;
    s32 info;
} Record;

typedef struct {
    u8 pad[0x1c];
    s32 count, total;
    u8 pad24[0x18];
    s32 recordCount;
    Record records[10];
    s32 ids[10];
    u8 padB8[0x170];
    s32 active[10];
    u8 enabled;
    u8 pad251[0x478];
    u8 index[0x130];
    u8 saved[10];
    char names[10][16];
    u8 types[10];
    u8 pad8ad[3];
    s32 values[10];
} State;
extern State D_00172160;

typedef struct {
    char names[10][16];
    u8 slots[10][8], padF0[10];
    u8 types[10], ids[10], levels[10], flags[10], pad122[0x52];
    s32 values[10];
    u8 pad19C[10], count;
} Table;
/* Other profile routines expose this slot as either a pointer or a word. */
extern union {
    Table *ptr;
    s32 word;
} D_0021DFE8;
extern void func_00160A70(s32);
extern u8 func_0015C770(void);
extern s32 func_0015C748(void);
extern char *func_0011A9EC(char *, const char *);
extern void func_0015B960(void);

void func_0015C2D8(const Event *event) {
    Record filtered[10];
    s32 remove, i, id, first, count;

    if (!event)
        return;
    if (event->kind == 0) {
        D_00172160.active[D_00172160.count] = event->id;
        D_00172160.index[event->id] = D_00172160.count;
        ++D_00172160.count;
        if (D_00172160.enabled)
            func_00160A70(event->id);
    }
    if (event->kind != 1)
        return;
    remove = 1;
    if (func_0015C770() && event->id == func_0015C748())
        remove = 0;

    if (D_0021DFE8.ptr && remove) {
        first = -1;
        for (i = 0; i < 10; ++i) {
            if (D_0021DFE8.ptr->ids[i] != event->id)
                continue;
            if (first == -1)
                first = i;
            if (D_0021DFE8.ptr->levels[0] >= 7 && !D_00172160.saved[i]) {
                func_0011A9EC(D_00172160.names[i], D_0021DFE8.ptr->names[i]);
                D_00172160.types[i] = D_0021DFE8.ptr->types[i];
                D_00172160.values[i] = D_0021DFE8.ptr->values[i];
                D_00172160.saved[i] = 1;
            }
            --D_0021DFE8.ptr->count;
            D_00172160.total = D_0021DFE8.ptr->count;
            D_0021DFE8.ptr->names[i][0] = 0;
            if (i == 0 && D_00172160.enabled && D_0021DFE8.ptr->levels[0] < 7)
                D_0021DFE8.ptr->levels[0] = 7;
            else if (i != 0)
                D_0021DFE8.ptr->levels[i] = 0;

            D_0021DFE8.ptr->ids[i] = 0xFF;
            D_0021DFE8.ptr->types[i] = 0xFF;
            D_0021DFE8.ptr->values[i] = -1;
            D_0021DFE8.ptr->slots[i][0] = 0;
            D_0021DFE8.ptr->flags[i] = 0;
        }

        if (first != -1) {
            s32 key = D_00172160.ids[first];
            if (key != -1) {
                s32 kept = 0, k, j;
                for (k = 0; k < D_00172160.recordCount; ++k) {
                    if (D_00172160.records[k].id != key)
                        filtered[kept++] = D_00172160.records[k];
                }
                /* Address the first record directly for the copy back into the same table. */
                for (j = 0; j < kept; ++j)
                    (&D_00172160.records[0])[j] = filtered[j];
                D_00172160.recordCount = kept;
                D_00172160.ids[first] = -1;
            }
        }
        func_0015B960();
    }

    if (remove) {
        s32 slot;
        for (slot = 0; slot < D_00172160.count; ++slot) {
            if (D_00172160.active[slot] == event->id) {
                count = D_00172160.count;
                id = D_00172160.active[count - 1];
                D_00172160.active[slot] = id;
                D_00172160.index[id] = slot;
                break;
            }
        }
        --D_00172160.count;
    }
}

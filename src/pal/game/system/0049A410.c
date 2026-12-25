#include "common.h"

typedef struct {
    void *f0;
    void *f4;
} Item;

typedef struct {
    Item *item;
    void *f4;
} Entry;

typedef struct {
    s32 idx;
    s32 f4;
    s32 count;
    Entry *entries[8];
} Ring;

extern void func_00163990(void);
extern s32 func_004A3AF0(void *, void *, s32);

extern Ring D_002F3CD0;

s32 D_0021F690 = 0;

/* Read completion callback for queued assets: mode 1 counts retries and calls func_00163990
   after six; mode 0 marks the object ready, and every other mode than 1 moves to the next queue
   slot. */
void func_0049A410(s32 arg0, s32 mode) {
    if (mode == 1) {
        if (++D_0021F690 >= 6) {
            D_0021F690 = 0;
            func_00163990();
        }
        return;
    }
    if (mode == 0) {
        Entry *entry = D_002F3CD0.entries[D_002F3CD0.idx];
        Item *item = entry->item;
        if (item != NULL) {
            func_004A3AF0(entry->f4, item->f4, 0);
        }
    }
    D_0021F690 = 0;
    D_002F3CD0.idx = (D_002F3CD0.idx + 1) % 8;
    *(s32 *)((u8 *)&D_002F3CD0 + 8) -= 1;
}

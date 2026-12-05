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

void func_0049A410(s32 arg0, s32 mode) {
    if (mode == 1) {
        if (++D_0021F690 >= 6) {
            D_0021F690 = 0;
            func_00163990();
        }
        return;
    }
    if (mode == 0) {
        Entry *e = D_002F3CD0.entries[D_002F3CD0.idx];
        Item *it = e->item;
        if (it != NULL) {
            func_004A3AF0(e->f4, it->f4, 0);
        }
    }
    D_0021F690 = 0;
    D_002F3CD0.idx = (D_002F3CD0.idx + 1) % 8;
    *(s32 *)((u8 *)&D_002F3CD0 + 8) -= 1;
}

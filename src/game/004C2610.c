#include "common.h"

typedef struct { u8 pad0[8]; s32 flags; s32 item; u8 pad10[0x48]; s8 state[10]; u8 pad62[0x12]; } Entry;

extern s32 func_00505B20(void);
extern void *func_00510BE8(s32 arg0);
extern s32 func_004978C0(s32 i);
extern s32 func_0054A788(s32, s32, s32);
extern s32 func_00547D58(s32, s32);
extern Entry D_0030B7F8[];

/* Fills the player's ten slot states from the counts owned of the selected item and marks the record changed. */
void func_004C2610(void) {
    s32 i = 0;
    s32 kind = 1;
    s32 idx = func_00505B20();
    Entry *e = &D_0030B7F8[idx];
    u8 *q = func_00510BE8(idx);
    s32 item = func_004978C0(e->item);
    s32 count, last;

    for (; kind < 9; kind++) {
        for (count = func_0054A788(*(s32 *)(q + 0x26E4), item, kind); count > 0; count--) {
            e->state[i] = kind;
            i++;
        }
    }
    for (;;) {
        last = func_00547D58(*(s32 *)(q + 0x26E4), item);
        if (last >= 10) {
            last = 9;
        }
        if (i > last) {
            break;
        }
        e->state[i] = 0;
        i++;
    }
    for (; i < 10; i++) {
        e->state[i] = -1;
    }
    e->flags |= 0x10;
}

#include "common.h"

typedef struct {
    u8 pad0[0xA];
    s16 state;
} Entry;

/* Moves the entry from state 2 to state 3 when a is set. */
void func_00489C90(s32 a, long entry) {
    Entry *p = (Entry *)(u32)entry;

    if (p != 0 && a != 0 && p->state == 2) {
        p->state = 3;
    }
}

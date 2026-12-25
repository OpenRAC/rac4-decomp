#include "common.h"

typedef struct {
    u16 id;
    s16 b1;
    s16 b2;
    s16 b3;
    s32 f8;
    s32 wC;
    u32 w10;
    s32 w14;
    s32 w18;
    u8 pad1C[0x24];
    u8 active;
    u8 pad41[0xF];
} Record;

extern Record D_0034CF60[];
typedef struct {
    u16 next;
} Counter;

Counter D_0021F73C = { 0 };

static __inline__ void reset(Record *p) {
    p->b1 = -1;
    p->b2 = -1;
    p->b3 = -1;
    p->id = 0xFFFF;
    p->wC = 0;
    p->f8 = 0;
    p->w10 = 0xFFFFFFFF;
    p->w14 = 0;
    p->w18 = -1;
}

/* Claims a free record out of 12, resets it and gives it a new id; returns it, or 0 if all are used. */
u8 *func_L01_00627548(void) {
    u16 i;
    Record *record;

    for (i = 0; D_0034CF60[i].active != 0 && i < 12; i++) {
    }
    if (i == 12) {
        return 0;
    }
    reset(&D_0034CF60[i]);
    record = &D_0034CF60[i];
    record->active = 1;
    record->id = D_0021F73C.next++;
    return (u8 *)record;
}

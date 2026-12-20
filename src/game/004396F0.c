/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/00439CE8.c, with the US names. */
#include "common.h"

typedef struct Stream {
    s32 state : 8;
    s32 id : 4;
    s32 key : 16;
    s32 grp : 4;
} Stream;

typedef struct Ent {
    u8 pad0[0x1A];
    s16 idx;
    s32 id;
} Ent;

typedef struct Cls {
    u8 pad0[0xD];
    u8 count;
    u8 padE[0x1A];
    Ent *ents;
} Cls;

typedef struct Sound {
    u8 pad0[0x90];
    s32 banks[16];
} Sound;

typedef struct Keys {
    u8 pad0[4];
    s16 key[16];
} Keys;

extern u8 D_00243750[];
extern Cls *D_00242C00[];
extern Sound D_001D2200;
extern Keys D_0020B9C0;

void func_004396F0(s32 bank, s64 arg1) {
    Stream *s = (Stream *)(s32)arg1;
    Cls *c;
    s32 i;

    if (bank != 0) {
        c = D_00242C00[D_00243750[s->key]];
        for (i = 0; i < c->count; i++) {
            c->ents[i].id = s->id;
            c->ents[i].idx = i;
        }
        D_001D2200.banks[s->id] = bank;
        s->state = 5;
        return;
    }
    if (D_0020B9C0.key[s->grp] == -1) {
        D_0020B9C0.key[s->grp] = s->key;
    }
    s->state = 0;
}

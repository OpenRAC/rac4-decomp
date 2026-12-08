#include "common.h"

typedef struct {
    s32 id : 16;
    s32 value : 14;
    s32 rank : 2;
    s32 data;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
} Slot;

typedef struct {
    s16 f0;
    s16 head;
    s16 count;
    s16 f6;
    Slot slots[16];
} Ring;

extern Ring D_0023F3A8;
extern s32 D_00222110__pal[2];
extern s32 func_004FE948(void *, s32, s32, s32);
extern s32 func_0045EE70(s32 index, s16 rank);

/* Inserts a slot in the 16-slot ring: advances the head, shifts the slots from the head down to the place func_0045EE70 picks by rank, then fills that place. */
void func_0045EBE8(s16 id, s16 value, s16 rank, s32 data, f32 x, f32 y, f32 z, f32 w)
{
    s32 i;
    s32 place;
    s32 prev;

    if (value <= -1) {
        value = -1;
    }
    D_0023F3A8.head = func_004FE948(D_00222110__pal, D_0023F3A8.head + 1, 0, 0xF);
    D_0023F3A8.count++;
    place = func_0045EE70(D_0023F3A8.head, rank);
    for (i = D_0023F3A8.head; i != place; i = prev) {
        prev = func_004FE948(D_00222110__pal, i - 1, 0, 0xF);
        D_0023F3A8.slots[i].id = D_0023F3A8.slots[prev].id;
        D_0023F3A8.slots[i].value = D_0023F3A8.slots[prev].value;
        D_0023F3A8.slots[i].rank = D_0023F3A8.slots[prev].rank;
        D_0023F3A8.slots[i].data = D_0023F3A8.slots[prev].data;
        D_0023F3A8.slots[i].f8 = D_0023F3A8.slots[prev].f8;
        D_0023F3A8.slots[i].fC = D_0023F3A8.slots[prev].fC;
        D_0023F3A8.slots[i].f10 = D_0023F3A8.slots[prev].f10;
        D_0023F3A8.slots[i].f14 = D_0023F3A8.slots[prev].f14;
    }
    D_0023F3A8.slots[place].id = id;
    D_0023F3A8.slots[place].value = value;
    D_0023F3A8.slots[place].rank = rank;
    D_0023F3A8.slots[place].data = data;
    D_0023F3A8.slots[place].f8 = x;
    D_0023F3A8.slots[place].fC = y;
    D_0023F3A8.slots[place].f10 = z;
    D_0023F3A8.slots[place].f14 = w;
}

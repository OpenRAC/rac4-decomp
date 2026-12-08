#include "common.h"

typedef struct Info {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 shared;
    u8 fA[2];
    s32 duration;
    s32 f10;
    u8 f14[0xC];
} Info;

typedef struct Slot {
    s32 id;
    s32 f4;
    s32 f8;
    s32 start;
    s32 held;
    s32 f14;
} Slot;

typedef struct Type3 {
    u8 pad[0x28];
    s32 f28;
} Type3;

extern s32 func_0047D4E8(void);
extern void func_004E2B60(s32, s32, s32, s32, s32);
extern Info D_003D8560[];
extern Slot D_003D8700[];
extern s32 D_0021DE40[1];
extern Type3 *D_00242D00[];
extern u8 D_00245EDB[];

/* Unless the state flags block it, clears expired slots, returns if id already holds a slot and D_003D8560[id].shared
   is set, otherwise stores id and arg2 in a free (or the oldest) of 8 slots and calls func_004E2B60 when
   D_003D8560[id].f10 is not negative. */
void func_0047D7B0(s32 arg0, s32 id, s32 arg2) {
    u8 *state;
    Slot *found;
    s32 i;
    s32 index;

    state = (u8 *)func_0047D4E8();
    if (state[1] != 0 || state[0] == 0 || state[3] == 0) {
        return;
    }
    found = 0;
    for (i = 0; i < 8; i++) {
        Slot *slot = &D_003D8700[i];
        s32 duration = D_003D8560[D_003D8700[i].id].duration;
        if ((D_003D8700[i].held == 0 && duration > 0 && D_0021DE40[0] - D_003D8700[i].start >= duration) || D_0021DE40[0] < D_003D8700[i].start) {
            slot->f4 = 0;
            slot->id = 0;
            slot->f8 = -1;
            slot->held = 0;
            slot->start = 0;
            slot->f14 = -1;
        }
        if (D_003D8700[i].id == 0) {
            found = &D_003D8700[i];
        } else {
            if (D_003D8700[i].id == id && D_003D8560[id].shared != 0) {
                return;
            }
            if (found == 0) {
                found = &D_003D8700[i];
            } else if (found->id != 0 && D_003D8700[i].start < found->start) {
                found = &D_003D8700[i];
            }
        }
    }
    found->id = id;
    found->f8 = arg2;
    found->f4 = 0;
    found->start = D_0021DE40[0];
    found->f14 = -1;
    index = D_003D8560[id].f10;
    if (index >= 0) {
        func_004E2B60(D_00242D00[D_00245EDB[0]]->f28 + index * 32, 0, 0, 0, 0x400);
    }
}

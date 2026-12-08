#include "common.h"

typedef struct Slot {
    s32 kind;
    u8 *owner;
    s32 f8;
    s32 start;
    s32 held;
    s32 f14;
} Slot;
typedef struct Info {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 shared;
    u8 fA[2];
    s32 duration;
    u8 f10[0x10];
} Info;

extern Slot D_003B7F30[8];
extern Info D_003B7D90[];
extern s32 D_0021DE40[1];
extern s32 func_0047D4E8(void);
extern u8 *func_L00_005F44F8(const u8 *object);

/* Unless the state flags block it, clears expired slots and stores kind, owner and arg2 in a free (or the oldest) of 8 slots. */
void func_L01_005A8AE8(s32 kind, u8 *owner, s32 arg2)
{
    u8 *state;
    Slot *found;
    s32 i;
    u8 *info;

    state = (u8 *)func_0047D4E8();
    if (state[1] != 0 || state[0] == 0 || state[3] == 0)
        return;
    found = 0;
    for (i = 0; i < 8; i++) {
        Slot *slot = &D_003B7F30[i];
        s32 duration = D_003B7D90[D_003B7F30[i].kind].duration;
        if ((D_003B7F30[i].held == 0 && duration > 0 && D_0021DE40[0] - D_003B7F30[i].start >= duration) || D_0021DE40[0] < D_003B7F30[i].start) {
            slot->owner = 0;
            slot->kind = 0;
            slot->f8 = -1;
            slot->held = 0;
            slot->start = 0;
            slot->f14 = -1;
        }
        if (D_003B7F30[i].kind == 0) {
            found = &D_003B7F30[i];
        } else {
            if (D_003B7F30[i].kind == kind && D_003B7D90[kind].shared && D_003B7F30[i].owner == owner)
                return;
            if (found == 0)
                found = &D_003B7F30[i];
            else if (found->kind != 0 && D_003B7F30[i].start < found->start)
                found = &D_003B7F30[i];
        }
    }
    info = func_L00_005F44F8(owner);
    found->kind = kind;
    found->f8 = arg2;
    found->owner = owner;
    found->start = D_0021DE40[0];
    found->held = 0;
    found->f14 = info ? *(s32 *)(info + 0xC) : -1;
}

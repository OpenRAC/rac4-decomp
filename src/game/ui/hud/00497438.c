#include "common.h"

typedef struct Rec54 {
    char pad0[0x14];
    s32 f14;
    s32 f18;
    char pad1C[0x38];
} Rec54;

extern Rec54 D_002F32B8[];

/* Stores the menu lock value and the owner allowed to pass it in a player's UI record. */
void func_00497438(s32 player, s32 lock, s32 owner) {
    Rec54 *record = D_002F32B8 + player;
    record->f14 = lock;
    record->f18 = owner;
}

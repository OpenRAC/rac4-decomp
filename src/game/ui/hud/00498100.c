#include "common.h"

extern u8 D_2F32B8[];

/* Returns the byte at 0x1C of a player's UI record. */
u8 func_00498100(s32 player) {
    u8 *record = &D_2F32B8[player * 0x54];
    return record[0x1C];
}

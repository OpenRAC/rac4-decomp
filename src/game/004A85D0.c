#include "common.h"
#include "names/game.h"

extern s32 angle_to_sector(f32, s32);
extern u8 D_003D17E0[];

/* Return the byte of table D_003D17E0 at the index `angle_to_sector` gives for 0x20. */
u8 func_004A85D0(f32 angle) {
    return *(angle_to_sector(angle, 0x20) + D_003D17E0);
}

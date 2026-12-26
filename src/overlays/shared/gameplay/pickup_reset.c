#include "common.h"
#include "names/game.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L40_00422678 (src/levels/shared/L40_00420998.c, GPL-3.0), the same code in both games. */

extern void moby_set_state(u8 *, s32, s32);
extern void pickup_release_effect(u8 *);
extern s32 pickup_is_health(u8 *);
extern void pickup_spawn_display_model(u8 *);
/* Puts a live pickup back into its idle visible state: state 1, class flags and collision
   restored, full opacity and scale value 1.0. */
void pickup_reset(u8 *pickup) {
    u8 *pvars;
    if (pickup == 0) {
        return;
    }
    if (pickup[32] == 254) {
        return;
    }
    if (pickup[32] == 253) {
        return;
    }
    pvars = *(u8 **)(pickup + 0xAC);
    moby_set_state(pickup, 1, -1);
    *(u16 *)(pickup + 52) &= 0xFFBE;
    *(u16 *)(pickup + 52) |= *(u16 *)(*(u8 **)(pickup + 36) + 68) & 0x1000;
    *(s32 *)(pickup + 152) = *(s32 *)(*(u8 **)(pickup + 36) + 16);
    pickup[0x2C] = 255;
    pickup_release_effect(pickup);
    *(f32 *)(pvars + 0x50) = 1.0f;
    *(u16 *)(pickup + 52) |= 0x1000;
    if (pickup_is_health(pickup) != 0) {
        pickup_spawn_display_model(pickup);
    }
}

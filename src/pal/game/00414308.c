#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 current_level;
extern s32 current_challenge_index;
extern u8 *moby_spawn_pal(s32, s32);
extern void moby_set_rgb_pal(u8 *, s32, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void moby_update_bounds(u8 *);

// Spawns a moby of class 0x7A with 0x80 bytes of data at pos (not in the cases checked through
// `is_online_game`/D_0021EE58 and `current_level`/D_0021F218): grey colour, alpha 0x80, dir, two random spins
// between 0.12566371 and 0.25132743, time at +0x18/+0x1A, and mode (2 becomes 1 with +0x20 set;
// mode 0 also scales it by 0.5..0.75). Returns the moby or NULL.
u8 *func_00414308(u128 *pos, u128 *dir, s32 time, s32 mode, s32 bit, s32 arg5) {
    u8 *moby;
    u8 *vars;

    if (is_online_game == 0 && D_0021EE58 == 1) {
        return NULL;
    }
    if ((current_level == 1 || current_level == 0x15) && (current_challenge_index == 0x10 || current_challenge_index == 0x19)) {
        return NULL;
    }
    moby = moby_spawn_pal(0x7A, 0x80);
    if (moby == NULL) {
        return NULL;
    }
    vars = *(u8 **)(moby + 0xAC);
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    moby[0x31] = 1;
    moby[0x23] = 0x80;
    *(s32 *)(vars + 0x24) = arg5;
    moby_set_rgb_pal(moby, 0x7F, 0x7F, 0x7F);
    *(u128 *)(moby + 0x10) = *pos;
    *(u128 *)(vars + 0) = *dir;
    *(s16 *)(vars + 0x28) = 0;
    *(f32 *)(vars + 0x10) = rand_range_pal(0.12566371f, 0.25132743f);
    *(f32 *)(vars + 0x14) = rand_range_pal(0.12566371f, 0.25132743f);
    *(s16 *)(vars + 0x18) = time;
    *(s16 *)(vars + 0x1A) = time;
    if (mode == 2) {
        mode = 1;
        *(s32 *)(vars + 0x20) = 1;
    }
    if (mode == 0) {
        *(f32 *)(moby + 0x70) *= rand_range_pal(0.5f, 0.75f);
    }
    *(f32 *)(vars + 0x1C) = *(f32 *)(moby + 0x70);
    moby[0x67] = mode | (bit << 1);
    moby_update_bounds(moby);
    return moby;
}

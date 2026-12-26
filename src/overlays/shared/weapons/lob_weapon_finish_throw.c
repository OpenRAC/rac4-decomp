#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

void func_L00_0066D220(s32, s32, s32);
extern s32 lob_weapon_thrown_flags[];

typedef struct { u8 pad0[0x2F10]; s32 player_index; } LobWeaponHero;

// Run func_L00_0066D220 (1, 0, param) and clear the `lob_weapon_thrown_flags` entry indexed by
// the player's +0x2F10 word.
void lob_weapon_finish_throw(s32 param, LobWeaponHero *player) {
    func_L00_0066D220(1, 0, param);
    lob_weapon_thrown_flags[player->player_index] = 0;
}

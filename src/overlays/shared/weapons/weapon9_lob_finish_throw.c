#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

void func_00626D50(s32, s32, s32);
extern s32 weapon9_lob_thrown_flags[];

typedef struct { u8 pad0[0x2F10]; s32 player_index; } LobReleaseHero;

// Run func_00626D50 (2, 0, param) and clear the `weapon9_lob_thrown_flags` entry indexed by
// the player's +0x2F10 word.
void weapon9_lob_finish_throw(s32 param, LobReleaseHero *player) {
    func_00626D50(2, 0, param);
    weapon9_lob_thrown_flags[player->player_index] = 0;
}

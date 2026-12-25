#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 current_level;
extern s32 current_challenge_index;
extern u32 D_00171C94[];
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 player);
extern s32 func_004CCFD8(s32 category);
extern s32 func_004CDC60(s32 category);
extern s32 func_0047D4E8(void);
extern u8 func_0047D278(s32 level);
extern s32 func_00548DA0(u8 *progress, s32 level);

/* Returns whether an item entry can be shown. Entries 8 and 9 always can; the others depend on
   ownership, or on the player's settings bits in online play. */
s32 func_004CD640(s32 category)
{
    u8 *player;
    u8 *scenario;
    s32 level;

    if ((u32)category - 8 < 2) {
        return 1;
    }
    if (category < 8) {
        if (is_online_game == 0 && D_0021EE58 == 1) {
            player = local_hero_get(gui_context_current());
            level = func_004CCFD8(category);
            return func_00548DA0(*(void **)(player + 0x26E4), level);
        }
        scenario = (u8 *)func_0047D4E8();
        if (scenario != 0 && *(s32 *)(scenario + 0x1D0) == 0) {
            return 0;
        }
        if (current_level == 1 && current_challenge_index == 0 &&
            (D_00171C94[0] & 0x10000000) == 0) {
            return 0;
        }
        return func_0047D278(func_004CDC60(category));
    } else {
        player = local_hero_get(gui_context_current());
        level = func_004CDC60(category);
        return func_00548DA0(*(void **)(player + 0x26E4), level);
    }
}

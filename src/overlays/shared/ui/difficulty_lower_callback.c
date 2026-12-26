/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

void func_00568380(void);
extern u32 game_difficulty;
extern s32 difficulty_lowered_by_offer[];

/* Callback of the offer to make the game easier: when accepted, sets `difficulty_lowered_by_offer` and lowers the
   difficulty by one; then closes through func_00568380. */
void difficulty_lower_callback(s32 enabled)
{
    if (enabled) {
        difficulty_lowered_by_offer[0] = 1;
        --game_difficulty;
    }
    func_00568380();
}

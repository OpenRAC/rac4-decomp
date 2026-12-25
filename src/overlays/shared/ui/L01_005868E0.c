/* cflags: -O2 -G8 */
#include "common.h"
#include "names/resident_data.h"

void func_00568380(void);
extern u32 game_difficulty;
extern s32 D_00368BE8[];

/* Callback of the offer to make the game easier: when accepted, sets D_00368BE8 and lowers the
   difficulty by one; then closes through func_00568380. */
void func_L01_005868E0(s32 enabled)
{
    if (enabled) {
        D_00368BE8[0] = 1;
        --game_difficulty;
    }
    func_00568380();
}

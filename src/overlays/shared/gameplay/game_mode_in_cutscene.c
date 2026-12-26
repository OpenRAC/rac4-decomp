/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 D_0021E814_[];
extern s32 game_state_view[];
#define D_0021E814 (D_0021E814_[0])
#define D_0021DDB4 (D_0021DDB4_[0])

/* Returns 1 when D_0021E814 or the game state equals 2, probably meaning a cutscene is running. */
s32 game_mode_in_cutscene(void) {
    s32 result;

    result = 0;
    if (D_0021E814 == 2 || game_state == 2) {
        result = 1;
    }
    return result;
}

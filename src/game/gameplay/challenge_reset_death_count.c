#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_0046B8C8(void);
s32 challenge_death_count = 0;
/* Clears the block via func_0046B8C8, then resets the global flag at `challenge_death_count`. */
void challenge_reset_death_count(void) {
    func_0046B8C8();
    challenge_death_count = 0;
}

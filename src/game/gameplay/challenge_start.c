#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void challenge_reset_death_count(void);
extern s32 current_level;
extern s32 D_241B00_[];
#define D_241B00 (D_241B00_[0])

void *challenge_hooks = 0;
s32 current_challenge_index = 0;
u8 D_0021F1B0 = 0;

/* Calls `challenge_reset_death_count`, sets a flag and the state word from challenge, then calls the callback at `challenge_hooks` + 4. */
void challenge_start(s32 challenge) {
    void (*fn)(s32);
    challenge_reset_death_count();
    if (current_level == 1 || current_level == 0x15) {
        if (current_challenge_index < 8 && D_241B00 == 0) {
            D_0021F1B0 = 1;
        }
    }
    current_challenge_index = challenge;
    fn = *(void (**)(s32))((u8 *)challenge_hooks + 4);
    fn(challenge);
}

#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct { unsigned int f0, f4, f8, fc; } CreditsEntry;
typedef struct { int f0, f4; CreditsEntry *f8, *fc; int entry_count; } CreditsState;
extern CreditsState credits_state[];
/* Relocate the table entries relative to its base. */
void text_screen_fix_table(void) {
    int i = 0;
    credits_state[0].fc = credits_state[0].f8;
    credits_state[0].entry_count = credits_state[0].fc->f0 >> 4;
    if (credits_state[0].entry_count != 0) {
        do {
            credits_state[0].fc[i].f0 += (unsigned int) credits_state[0].fc;
            i++;
        } while (i < credits_state[0].entry_count);
    }
}

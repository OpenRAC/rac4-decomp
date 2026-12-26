/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; char rest[0xC]; } Entry;
extern Entry D_004C8BD8[];
/* Ticks ten records: counts idle frames up to 10 while the first word is 0, and clears that word
   when the countdown in the third word reaches 0. */
void hero_prompt_states_tick(void) {
    Entry *entry;
    entry = D_004C8BD8;
    do {
        s32 timer;
        if (entry->f0 == 0) {
            s32 next = entry->fC + 1;
            entry->fC = next < 11 ? next : 10;
        } else {
            entry->fC = 0;
        }
        timer = entry->f8;
        if (timer != 0) {
            timer--;
            entry->f8 = timer;
            if (timer == 0) {
                entry->f0 = 0;
            }
        }
        entry++;
    } while ((s32)entry < (s32)(D_004C8BD8 + 10));
}

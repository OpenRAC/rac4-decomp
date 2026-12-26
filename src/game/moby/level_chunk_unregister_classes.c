#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * rac3-decomp/src/levels/shared/L01_0042B4F8.c func_L01_0042C370.
 * Independently reconstructed from RAC4 PAL retail. */

typedef struct {
    u8 prefix[0x8C];
    s16 count;
} State;
extern State level_load_state;
extern void moby_extra_class_pop(void);
/* Removes every class that the current chunk added, last first. */
void level_chunk_unregister_classes(void)
{
    while (level_load_state.count > 0) {
        moby_extra_class_pop();
        level_load_state.count--;
    }
}

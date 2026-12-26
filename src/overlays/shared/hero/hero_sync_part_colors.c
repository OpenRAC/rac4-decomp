#include "common.h"
#include "names/levels.h"

// Copies the 64-bit value at +0x38 of the object at +0x2EF0 into both
// objects of each of the 6 entries (stride 0x50) that have one.

typedef struct Moby {
    char _p0[0x38];
    s64 light_word;
} Moby;

void hero_sync_part_colors(u8 *hero) {
    s32 i;
    s32 j;
    Moby *part;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            part = *(Moby **)(hero + i * 0x50 + 0x22F0);
            if (j == 1) {
                part = *(Moby **)(hero + i * 0x50 + 0x22F4);
            }
            if (part != 0) {
                part->light_word = (*(Moby **)(hero + 0x2EF0))->light_word;
            }
        }
    }
}

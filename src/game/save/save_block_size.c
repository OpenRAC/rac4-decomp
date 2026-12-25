#include "common.h"
#include "names/game.h"

/* Returns the packed size of a section table: a header and trailer of 8 bytes each way plus, for
   every section until the null one, its 8-byte header and data rounded up to 4. */
s32 save_block_size(s32 *table) {
    s32 total = 8;

    if (*table != 0) {
        do {
            s32 section_size = table[1];
            total += 8;
            table += 4;
            total += section_size;
            total = (total + 3) & ~3;
        } while (*table != 0);
    }

    return total + 8;
}

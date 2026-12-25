#include "common.h"
#include "names/game_data.h"

/* The grid of objects for the collision tests: 4,096 cells, each with the number of its entry in bits 0 to 15 and the
 * count of its objects in bits 16 to 23, then the entries of eight words. */
extern s32 moby_grid[];

/* Walks the cells of the object grid and the objects of each cell that has any; no result is kept. */
void func_0046D600(void) {
    s32 i, j;

    for (i = 0; i < 0x1000; i++) {
        s32 cell = moby_grid[i];

        if (cell != 0) {
            s32 *entry = &moby_grid[0x1000 + (cell & 0xFFFF) * 8];
            s32 part = 0;
            s32 count = (cell >> 16) & 0xFF;

            for (j = 0; j < count; j++) {
                /* FAKEMATCH: a test and a load whose value nobody reads. The first life pass removes the load, the second one
                 * the empty branch: no code is left, but the disc skips the registers they held ($v0, $a1, $a2). */
                s32 *object = &entry[part * 8 + j];

                if (object[0] != 0) {
                    object = (s32 *)object[1];
                }
            }
        }
    }
}

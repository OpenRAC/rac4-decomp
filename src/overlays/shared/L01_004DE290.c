#include "common.h"
#include "names/level_01.h"
extern u8 *moby_array;
extern u8 *moby_array_end;

/* For every moby of class 0x2112, goes through its eight 0x24-byte pvar entries and sets the
   byte at +0x72 to 10 in each one that is in use. */
void func_L01_004DE290(void) {
    u8 *moby = moby_array;
    while (moby < moby_array_end) {
        if (*(s16 *)(moby + 0xBC) == 0x2112) {
            u8 *slot = *(u8 **)(moby + 0xAC);
            u8 *end = slot + 0x120;
            do {
                s16 value = *(s16 *)(slot + 0x50);
                if (value != -1 || *(s32 *)(slot + 0x54) != value) {
                    *(u8 *)(slot + 0x72) = 0xA;
                }
                slot += 0x24;
            } while ((s32)slot < (s32)end);
        }
        moby += 0x100;
    }
}

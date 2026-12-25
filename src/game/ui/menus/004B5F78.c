#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void fill_words(void *p, s32 v, s32 n);
extern s32 *hero_count_ptr;
extern u8 D_3098F0[];

/* Clears the 0x7E0 bytes at D_3098F0, then zeroes the first four words of each 0x1F8-byte record up to the count at `hero_count_ptr`. */
void func_004B5F78(void) {
    u8 *p;
    s32 i;

    fill_words(D_3098F0, 0, 0x7E0);
    i = 0;
    if (*hero_count_ptr > 0) {
        p = D_3098F0;
        do {
            *(s32 *)(p + 0) = 0;
            i++;
            *(s32 *)(p + 4) = 0;
            *(s32 *)(p + 8) = 0;
            *(s32 *)(p + 0xC) = 0;
            p += 0x1F8;
        } while (i < *hero_count_ptr);
    }
}

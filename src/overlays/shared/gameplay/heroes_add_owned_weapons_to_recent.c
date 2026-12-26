#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern char hero_list_full[];
void func_L00_006FF1F8(s32 a, s32 b, s32 c);
s32 func_L00_00700708(s32 a, s32 b);

/* For each entry, apply func_L00_006FF1F8 to each of 20 slots func_L00_00700708 accepts. */
void heroes_add_owned_weapons_to_recent(void) {
    char *p;
    s32 i;
    s32 j;
    s32 h;

    p = hero_list_full;
    i = 0;
    while (i < *hero_count_ptr) {
        h = *(s32 *)(p + 0x26E4);
        for (j = 0; j < 20; j++) {
            if (func_L00_00700708(h, j) != 0) {
                func_L00_006FF1F8(*(u8 *)(p + 0x2FEA), j, -1);
            }
        }
        i++;
        p = hero_list_full + i * 0x31F0;
    }
}

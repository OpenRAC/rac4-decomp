#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Slot {
    s16 f0;
    u8 f2;
    u8 pad3;
    s32 f4;
    u8 pad8[0x1C];
} Slot;

typedef struct Owner {
    u8 pad0[0x50];
    Slot f50[8];
    s32 f170;
} Owner;

extern u8 *moby_array;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[];

/* Counts how many mobys of a class (any when -1) the wave holds, from its eight entries and its
   moby group; class 0x253B counts as 0x99C. */
s32 spawn_wave_count_class(Owner *wave, s32 class_id) {
    s32 i;
    u16 *ent;
    s32 count;
    u8 *r;

    if (wave == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        if (wave->f50[i].f4 != -1) {
            if (class_id == -1 || *(s16 *)(moby_array + 0xBC + (wave->f50[i].f4 << 8)) == class_id) {
                count++;
            }
        } else if (wave->f50[i].f0 != -1) {
            if (class_id == -1 || wave->f50[i].f0 == class_id || (wave->f50[i].f0 == 0x253B && class_id == 0x99C)) {
                count += wave->f50[i].f2;
            }
        }
    }
    if (wave->f170 != -1) {
        ent = moby_group_lists[wave->f170];
        while ((wave->f170 & 0xFF) != 0xFF && wave->f170 <= moby_group_last_index && ent != 0
               && ((s16)ent[-1] >= 0 || ent == moby_group_lists[wave->f170])) {
            r = moby_array + ((*ent & 0x7FFF) << 8);
            if (r == 0) {
                break;
            }
            if (class_id == -1 || *(s16 *)(r + 0xBC) == class_id) {
                count++;
            }
            ent++;
        }
    }
    return count;
}

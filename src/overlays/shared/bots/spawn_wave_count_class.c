#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 moby_array;
extern s32 moby_group_last_index;
extern s16 *moby_group_lists[];

typedef struct {
    s16 class_id;
    u8 count;
    u8 f3;
    s32 moby_index;
    u8 pad8[0x1C];
} SpawnEntry;

typedef struct {
    u8 pad0[0x50];
    SpawnEntry entries[8];
    s32 group;
} SpawnWave;

/* Counts how many mobys of a class (any when -1) the wave holds, from its eight entries and its
   moby group; class 0x253B counts as 0x99C. */
s32 spawn_wave_count_class(SpawnWave *wave, s32 class_id) {
    s32 count;
    s32 i;
    s16 *index;
    u8 *obj;

    if (wave == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        if (wave->entries[i].moby_index != -1) {
            if (class_id == -1 || *(s16 *)((wave->entries[i].moby_index << 8) + moby_array + 0xBC) == class_id) {
                count++;
            }
        } else {
            if (wave->entries[i].class_id != -1 &&
                (class_id == -1 || wave->entries[i].class_id == class_id || (wave->entries[i].class_id == 0x253B && class_id == 0x99C))) {
                count += wave->entries[i].count;
            }
        }
    }
    if (wave->group != -1) {
        for (index = moby_group_lists[wave->group];
             (wave->group & 0xFF) != 0xFF && wave->group <= moby_group_last_index && index != 0 &&
             (index[-1] >= 0 || index == moby_group_lists[wave->group]);
             index++) {
            obj = (u8 *)(moby_array + ((*(u16 *)index & 0x7FFF) << 8));
            if (obj == 0) {
                break;
            }
            if (class_id == -1 || *(s16 *)(obj + 0xBC) == class_id) {
                count++;
            }
        }
    }
    return count;
}

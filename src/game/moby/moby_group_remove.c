/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* US port of the matched PAL object-list removal routine. */
typedef struct { s16 v[24]; } RemovalEntry;
extern s32 moby_group_member_lists[];
extern RemovalEntry moby_runtime_group_members[];
extern s32 moby_group_first_table_index;
extern u8 *moby_array;
/* Removes a moby from group `group`, closing the gap and keeping the end mark, and returns whether
   it was found. */
s32 moby_group_remove(s32 group, u8 *moby) {
    RemovalEntry *members;
    s32 moby_index;
    s32 i;
    if (*(RemovalEntry **)((u8 *)((RemovalEntry * *)&moby_group_member_lists) + group * 4) == 0) {
        return 0;
    }
    members = (RemovalEntry *)((u8 *)((RemovalEntry *)&moby_runtime_group_members) + (group - moby_group_first_table_index) * 48);
    moby_index = (moby - moby_array) >> 8;
    for (i = 0; i < 24; i++) {
        if ((members->v[i] & 0x7FFF) == moby_index) {
            moby[33] = 0xFF;
            if (members->v[i] & 0x8000) {
                if (i == 0) {
                    *(RemovalEntry **)((u8 *)((RemovalEntry * *)&moby_group_member_lists) + group * 4) = 0;
                } else {
                    members->v[i - 1] |= 0x8000;
                }
            } else {
                for (; i < 23; i++) {
                    members->v[i] = members->v[i + 1];
                }
            }
            return 1;
        }
    }
    return 0;
}


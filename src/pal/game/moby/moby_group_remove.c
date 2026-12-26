/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 D_001BBC40[];
extern s32 D_001D545C;
extern s32 func_L01_0043B568(s32 a0, s32 a1);
typedef s32 (*Fn438488)(s32, s32, void *);
extern u8 *func_L01_0045E420(s32);
extern s32 moby_group_first_table_index;
extern s32 D_001E0058;
extern s32 moby_group_member_lists[];
extern s32 D_001E00C8;
extern s32 moby_group_member_lists[];
typedef struct { s16 v[24]; } Ent_00438670;
extern Ent_00438670 moby_runtime_group_members[];
extern s32 moby_group_first_table_index;
extern u8 *moby_array;


/* localdecomp:start `moby_group_remove` */
extern s32 moby_group_member_lists[];
extern Ent_00438670 moby_runtime_group_members[];
typedef struct { s16 v[24]; } Ent_00438760;
extern s32 moby_group_first_table_index;
extern u8 *moby_array;
/* Removes a moby from group `group`, closing the gap and keeping the end mark, and returns whether
   it was found. */
s32 moby_group_remove(s32 group, u8 *moby) {
    Ent_00438760 *members;
    s32 moby_index;
    s32 i;
    if (*(Ent_00438760 **)((u8 *)((Ent_00438760 * *)&moby_group_member_lists) + group * 4) == 0) {
        return 0;
    }
    members = (Ent_00438760 *)((u8 *)((Ent_00438760 *)&moby_runtime_group_members) + (group - moby_group_first_table_index) * 48);
    moby_index = (moby - moby_array) >> 8;
    for (i = 0; i < 24; i++) {
        if ((members->v[i] & 0x7FFF) == moby_index) {
            moby[33] = 0xFF;
            if (members->v[i] & 0x8000) {
                if (i == 0) {
                    *(Ent_00438760 **)((u8 *)((Ent_00438760 * *)&moby_group_member_lists) + group * 4) = 0;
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
/* localdecomp:end `moby_group_remove` */

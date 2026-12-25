#include "common.h"

typedef struct {
    s32 f0[20];
    s32 f50;
    u8 pad54[0x10];
} Type1;

typedef struct {
    u8 pad0[0x28];
    Type1 f28[10];
    u8 pad410[0xA0];
    s32 f4B0[10];
} Type2;

extern Type2 D_1E0D78;

/* Adds up the players and the nonempty teams, finds the first flagged slot and that slot's
   position within its team. */
void func_L00_0077AE40(s32 *player_count, s32 *team_count, s32 *local_slot, s32 *member_index) {
    s32 i;
    s32 j;
    s32 none;
    i = 0;
    none = -1;
    do {
        if (D_1E0D78.f4B0[i] != 0 && *local_slot == none) {
            *local_slot = i;
        }
        if (D_1E0D78.f28[i].f50 > 0) {
            *player_count += D_1E0D78.f28[i].f50;
            *team_count += 1;
        }
        i += 1;
    } while (i < 10);

    i = 0;
    do {
        j = 0;
        while (j < D_1E0D78.f28[i].f50) {
            if (D_1E0D78.f28[i].f0[j] == *local_slot) {
                *member_index = j;
                break;
            }
            j += 1;
        }
        i += 1;
    } while (i < 10);
}

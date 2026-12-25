#include "common.h"
#include "names/pal/level_01.h"

typedef struct { s16 v[24]; } Ent_00438670;
extern Ent_00438670 D_0028C520[];
extern s32 D_00222E74;
extern s32 D_L01_00222E64;
extern u8 *moby_array;
extern s32 moby_group_lists[];

/* Points the first null `moby_group_lists` entry from cursor D_00222E74 at a D_0028C520 record for obj; 0xFF if none. */
s32 func_L01_0058CA00(u8 *obj) {
    s32 i;
    s32 idx;

    for (i = 0; i < 32; i++) {
        idx = D_L01_00222E64 + (D_00222E74 + i) % 32;
        if (moby_group_lists[idx] == 0) {
            break;
        }
    }
    if (i == 32) {
        return 0xFF;
    }
    i = (D_00222E74 + i) % 32;
    D_00222E74 = (i + 1) % 32;
    moby_group_lists[idx] = (s32)&D_0028C520[i];
    D_0028C520[i].v[0] = ((obj - moby_array) >> 8) | 0x8000;
    obj[0x21] = idx;
    return idx;
}

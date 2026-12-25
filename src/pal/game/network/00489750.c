#include "common.h"
#include "names/pal/game_data.h"

typedef struct TableEntry {
    s32 key;
    s32 value;
    u8 *record;
} TableEntry;

typedef struct Moby {
    u8 pad0[0x22];
    u8 x22;
    u8 pad23[0x99];
    s16 xBC;
} Moby;

extern TableEntry D_003F0E80[];
extern u8 D_003F0E8C[];
extern u8 D_003D8CD0[];
extern s16 extra_class_ids[];
extern s16 empty_class_ids[];
extern u8 D_00243480[];
extern u8 D_00246250[];

/* Returns the record of the moby's slot from the first or second list whose id matches, else the default record. */
u8 *func_00489750(Moby *m)
{
    if (D_003F0E80[0].key == -1) {
        return D_003D8CD0;
    }
    if (extra_class_ids[m->x22] != m->xBC) {
        if (empty_class_ids[m->x22] != m->xBC) {
            return D_003F0E8C;
        }
        return D_003F0E8C + D_00246250[m->x22] * 32;
    }
    return D_003F0E8C + D_00243480[m->x22] * 32;
}

/* cflags: -G16 */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 f0, f1;
    u16 pad2;
    s32 f4;
} Entry;

typedef struct {
    s32 f0;
    Entry entries[3];
    u8 pad1C[0x3F - 0x1C];
    u8 f3F;
    u8 pad40[0x162 - 0x40];
    s16 f162;
    u8 pad164[0x1E0 - 0x164];
} Profile;

extern Profile mp_profiles[];
extern s32 D_0021DAC8[4];
extern s32 D_00172210[];
extern s32 mp_active_profile_index;
typedef struct {
    u8 pad00[4];
    u8 sound, text;
    u8 pad06[6];
    s32 f0C;
    u8 pad10[8];
    s32 first[3][4], second[3][4], values[3][4];
} Options;

extern Options D_00171DB8;

/* Copy one profile's settings into the selected slot. */
void func_L00_005C9B98(s32 profile, s32 slot)
{
    Profile *selected = &mp_profiles[profile];
    s32 i;
    D_0021DAC8[slot] = profile;
    D_00172210[0] = selected->f0;
    mp_active_profile_index = profile;
    for (i = 0; i < 3; ++i) {
        s32 first = i == 0 ? selected->entries[0].f0 : (selected->entries[i].f0 ^ 1);
        D_00171DB8.second[i][slot] = first;
        D_00171DB8.first[i][slot] = selected->entries[i].f1 ^ 1;
        D_00171DB8.values[i][slot] = selected->entries[i].f4;
    }
    D_00171DB8.text = selected->f3F == 0;
    D_00171DB8.sound = D_00171DB8.text;
    D_00171DB8.f0C = selected->f162;
}

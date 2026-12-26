/* cflags: -G16 */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0, f1;
    u16 pad2;
    s32 setting_value;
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
extern s32 local_player_profile_indices[4];
extern s32 D_00172190[];
extern s32 mp_active_profile_index;
typedef struct {
    u8 pad00[4];
    u8 sound, text;
    u8 pad06[6];
    s32 f0C;
    u8 pad10[8];
    s32 first[3][4], second[3][4], values[3][4];
} GameSettings;

extern GameSettings game_settings;

/* Copy one profile's settings into the selected slot. */
void mp_profile_apply_settings(s32 profile, s32 slot)
{
    Profile *selected = &mp_profiles[profile];
    s32 i;
    local_player_profile_indices[slot] = profile;
    D_00172190[0] = selected->f0;
    mp_active_profile_index = profile;
    for (i = 0; i < 3; ++i) {
        s32 first = i == 0 ? selected->entries[0].f0 : (selected->entries[i].f0 ^ 1);
        game_settings.second[i][slot] = first;
        game_settings.first[i][slot] = selected->entries[i].f1 ^ 1;
        game_settings.values[i][slot] = selected->entries[i].setting_value;
    }
    game_settings.text = selected->f3F == 0;
    game_settings.sound = game_settings.text;
    game_settings.f0C = selected->f162;
}

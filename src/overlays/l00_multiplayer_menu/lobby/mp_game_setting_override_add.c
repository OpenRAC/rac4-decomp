#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_0070C410(s32);
extern s32 mp_game_settings_insert_bits(s32 a0, s32 a1, s32 a2);

typedef struct {
    s32 f0;
    s32 group_index;
    s32 bit_mask;
    u8 is_grouped;
} GameSetting;

typedef struct {
    u8 is_set;
    s32 f4;
    s32 value;
} SettingOverride;

typedef struct {
    s32 f0[0x46];
    SettingOverride overrides[0x46];
} SettingOverrides;

typedef struct {
    u8 is_used;
    u8 pad1[7];
    s32 bit_mask;
    s32 fC;
    s32 packed_value;
} GroupOverride;

extern const GameSetting mp_game_setting_table[];
extern GroupOverride mp_game_setting_overrides[];

/* Records an override for a setting and, when the setting belongs to a shared group, adds it to
   that group mask and value. Returns 0 when the group already holds a conflicting override. */
s32 mp_game_setting_override_add(SettingOverrides *overrides, s32 setting, s32 kind, s32 value)
{
    s32 i = func_0070C410(setting);
    s32 result;

    overrides->overrides[i].is_set = 1;
    overrides->overrides[i].f4 = kind;
    overrides->overrides[i].value = value;
    result = 1;

    if (mp_game_setting_table[i].is_grouped != 0) {
        s32 group = mp_game_setting_table[i].group_index;
        s8 *base;
        s8 *b8;
        s8 *b10;
        s32 offset;
        s32 *mask;

        if (mp_game_setting_overrides[group].is_used != 0) {
            if (kind != 2 || mp_game_setting_overrides[group].fC != kind) {
                result = 0;
            }
        } else {
            mp_game_setting_overrides[group].is_used = result;
            mp_game_setting_overrides[group].fC = kind;
            mp_game_setting_overrides[group].bit_mask = 0;
        }

        base = (s8 *)mp_game_setting_overrides;
        b8 = base + 8;
        b10 = base + 0x10;
        offset = group * 0x14;
        mask = (s32 *)(b8 + offset);
        *mask |= mp_game_setting_table[setting].bit_mask;
        mp_game_settings_insert_bits(setting, (s32)(b10 + offset), value);
    }

    return result;
}

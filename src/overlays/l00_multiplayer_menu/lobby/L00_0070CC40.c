#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_0070C410(s32);
extern s32 mp_game_settings_insert_bits(s32 a0, s32 a1, s32 a2);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
} Type1;

typedef struct {
    u8 f0;
    s32 f4;
    s32 f8;
} Type2;

typedef struct {
    s32 f0[0x46];
    Type2 f118[0x46];
} Type3;

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    s32 fC;
    s32 f10;
} Type4;

extern const Type1 mp_game_setting_table[];
extern Type4 D_003F3F78[];

/* Records an override for a setting and, when the setting belongs to a shared group, adds it to
   that group mask and value. Returns 0 when the group already holds a conflicting override. */
s32 func_L00_0070CC40(Type3 *overrides, s32 setting, s32 kind, s32 value)
{
    s32 i = func_0070C410(setting);
    s32 result;

    overrides->f118[i].f0 = 1;
    overrides->f118[i].f4 = kind;
    overrides->f118[i].f8 = value;
    result = 1;

    if (mp_game_setting_table[i].fC != 0) {
        s32 group = mp_game_setting_table[i].f4;
        s8 *base;
        s8 *b8;
        s8 *b10;
        s32 offset;
        s32 *mask;

        if (D_003F3F78[group].f0 != 0) {
            if (kind != 2 || D_003F3F78[group].fC != kind) {
                result = 0;
            }
        } else {
            D_003F3F78[group].f0 = result;
            D_003F3F78[group].fC = kind;
            D_003F3F78[group].f8 = 0;
        }

        base = (s8 *)D_003F3F78;
        b8 = base + 8;
        b10 = base + 0x10;
        offset = group * 0x14;
        mask = (s32 *)(b8 + offset);
        *mask |= mp_game_setting_table[setting].f8;
        mp_game_settings_insert_bits(setting, (s32)(b10 + offset), value);
    }

    return result;
}

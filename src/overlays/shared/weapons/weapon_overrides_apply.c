#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0xB0];
} __attribute__((aligned(16))) WeaponDef;

typedef struct {
    s16 a[20];
    f32 b[20];
    f32 c[20];
    f32 d[20];
    f32 e[20];
    u8 pad[0x14];
    s32 id;
} WeaponOverrides;

extern WeaponOverrides weapon_overrides_data;

s32 weapon_overrides_checksum(void);
void weapon_override_value(s32, void *, s32);
void weapon_override_float_value(s32, void *, f32);
WeaponDef *func_L00_00700690(s32, s32);
u8 *func_L00_007006D0(s32, s32);

/* When the checksum of the override block matches its stored value, applies the positive
   per-weapon overrides for all 20 weapons. Changes to the first record go into a local copy, so
   only those to the second record persist. */
void weapon_overrides_apply(void) {
    WeaponDef weapon_copy;
    u8 *level_record;
    s32 weapon;
    f32 *b;

    if (weapon_overrides_checksum() == weapon_overrides_data.id) {
        b = weapon_overrides_data.b;
        for (weapon = 0; weapon < 20; weapon++) {
            weapon_copy = *func_L00_00700690(weapon, 0);
            level_record = func_L00_007006D0(weapon, 0);
            if (weapon_overrides_data.a[weapon] > 0) {
                weapon_override_value(weapon, weapon_copy.pad + 0x42, weapon_overrides_data.a[weapon]);
            }
            if (b[weapon] > 0.0f) {
                weapon_override_float_value(weapon, weapon_copy.pad + 0x48, b[weapon]);
            }
            if (weapon_overrides_data.c[weapon] > 0.0f) {
                weapon_override_float_value(weapon, weapon_copy.pad + 0x4C, weapon_overrides_data.c[weapon]);
            }
            if (weapon_overrides_data.d[weapon] > 0.0f) {
                weapon_override_float_value(weapon, level_record + 0x10, weapon_overrides_data.d[weapon]);
            }
            if (weapon_overrides_data.e[weapon] > 0.0f) {
                weapon_override_float_value(weapon, level_record + 0x14, weapon_overrides_data.e[weapon]);
            }
        }
    }
}

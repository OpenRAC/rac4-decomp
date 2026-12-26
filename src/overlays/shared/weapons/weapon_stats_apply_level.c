#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u8 padA[2];
    u16 fC;
    u16 fE;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1A;
    u16 f1C;
    u16 f1E;
    u8 pad20[8];
    u8 in_use;
    u8 f29;
    u8 f2A;
    u8 f2B;
    u8 pad2C[0xC];
    u16 f38;
    u16 f3A;
} WeaponDef;

extern s32 func_L00_006FF628(s32, s32);
extern WeaponDef *func_L00_00700690(s32, s32);

/* For each of weapons 1 to 19 that is in use, copies one of three stat sets into its current
   fields, chosen by whether the weapon level is below 9, equal to 9 or above. */
void weapon_stats_apply_level(s32 player) {
    s32 weapon;
    WeaponDef *weapon_data;
    s32 level;

    for (weapon = 1; weapon < 20; weapon++) {
        weapon_data = func_L00_00700690(weapon, 0);
        if (weapon_data->in_use != 0) {
            level = func_L00_006FF628(player, weapon);
            if (level < 9) {
                u16 a = weapon_data->fC, b = weapon_data->fE, c = weapon_data->f10, d = weapon_data->f12;
                u8 e = weapon_data->f2A;
                weapon_data->f29 = e; weapon_data->f38 = b; weapon_data->f8 = c; weapon_data->f6 = d; weapon_data->f4 = a;
            } else if (level == 9) {
                u16 a = weapon_data->f1C, b = weapon_data->f3A, c = weapon_data->f14, d = weapon_data->f18;
                u8 e = weapon_data->f2B;
                weapon_data->f29 = e; weapon_data->f38 = b; weapon_data->f8 = c; weapon_data->f6 = d; weapon_data->f4 = a;
            } else {
                u16 a = weapon_data->f1E, b = weapon_data->f3A, c = weapon_data->f16, d = weapon_data->f1A;
                u8 e = weapon_data->f2B;
                weapon_data->f29 = e; weapon_data->f38 = b; weapon_data->f8 = c; weapon_data->f6 = d; weapon_data->f4 = a;
            }
        }
    }
}

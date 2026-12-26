#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct UpgradeableWeaponMoby UpgradeableWeaponMoby;

typedef struct {
    u8 pad[0x33C];
    UpgradeableWeaponMoby *f33C;
} Type2;

struct UpgradeableWeaponMoby {
    u8 pad[0x20];
    u8 state;
    u8 pad21[0x53];
    s16 f74;
    u8 pad76[0x36];
    Type2 *pvars;
    u8 padB0[0xC];
    s16 class_id;
};

typedef struct {
    u8 pad[0x3C];
    s16 f3C;
} Type3;

extern s32 is_online_game;
extern void *weapon_def_get(s32 selector, s32 mode);
extern s32 menu_preview_owns_moby(UpgradeableWeaponMoby *object);

// Select the state word for the requested object and progression level.
void weapon_set_upgraded_appearance(UpgradeableWeaponMoby *object, s32 selector, s32 level)
{
    Type3 *description = weapon_def_get(selector, 0);
    s32 threshold = is_online_game == 1 ? 1 : 9;

    if (selector == 15) {
        UpgradeableWeaponMoby *linked;

        if (object->class_id != 0x2106 || menu_preview_owns_moby(object) != 0)
            return;
        linked = object->pvars->f33C;
        if (!linked || linked->state == 0xFE || linked->state == 0xFD)
            return;
        if (linked->class_id != 0x210B)
            return;
        object = linked;
    }

    object->f74 = 0;
    switch (selector) {
    case 2:
        if (level < threshold) {
            object->f74 = 0;
            return;
        }
        object->f74 = 1;
        break;
    case 3:
        if (level < threshold)
            object->f74 = 3;
        else
            object->f74 = 12;
        break;
    case 6:
        if (level < threshold) {
            object->f74 = 0;
            return;
        }
        object->f74 = 12;
        break;
    case 7:
        if (level >= threshold)
            goto set_six;
        object->f74 = 4;
        return;
    case 4:
        if (level < threshold)
            object->f74 = 3;
        else
            object->f74 = 12;
        break;
    case 8:
        if (level < threshold)
            object->f74 = 1;
        else
            object->f74 = 12;
        break;
    case 5:
        if (level < threshold)
            object->f74 = 1;
        else
            object->f74 = 2;
        break;
    case 15:
        if (level >= threshold) {
            object->f74 = 24;
            break;
        }
        if (is_online_game != 1) {
            object->f74 = 3;
            break;
        }
        object->f74 = 7;
        break;
    case 9:
        if (object->class_id == 0x24F2) {
            if (level >= threshold) {
                object->f74 = 1;
                break;
            }
            object->f74 = 0;
            return;
        }
        if (object->class_id != description->f3C)
            return;
        if (level >= threshold)
            object->f74 = 7;
        else
            object->f74 = 6;
        break;
    case 10:
        return;
    case 11:
        return;
    case 12:
        return;
    case 13:
        return;
    case 14:
        return;
    default:
        return;
    }
    return;
set_six:
    object->f74 = 6;
}

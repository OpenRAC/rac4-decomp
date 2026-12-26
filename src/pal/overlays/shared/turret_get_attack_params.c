#include "pal/station_object.h"
#include "names/pal/levels.h"

extern s32 turret_get_attack_type(const u8 *object);
extern u8 D_L01_003A6B00[][0x30];

const u8 *turret_get_attack_params(const StationObject *object)
{
    if (object->state == 3) {
        return D_L01_003A6B00[3];
    }
    switch (turret_get_attack_type((const u8 *)object)) {
    case 0:
    case 2:
    case 3:
    case 4:
    default:
        break;
    case 1:
        return D_L01_003A6B00[0];
    case 5:
        return D_L01_003A6B00[2];
    }
    return D_L01_003A6B00[1];
}

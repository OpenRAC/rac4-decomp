#include "pal/station_object.h"

extern s32 func_L01_0045C658(const u8 *object);
extern u8 D_L01_003A6B00[];
extern u8 D_L01_003A6B30[];
extern u8 D_L01_003A6B60[];
extern u8 D_L01_003A6B90[];

const u8 *func_L01_0045D1C0(const StationObject *object)
{
    if (object->state == 3) {
        return D_L01_003A6B90;
    }
    switch (func_L01_0045C658((const u8 *)object)) {
    case 0:
    case 2:
    case 3:
    case 4:
    default:
        break;
    case 1:
        return D_L01_003A6B00;
    case 5:
        return D_L01_003A6B60;
    }
    return D_L01_003A6B30;
}

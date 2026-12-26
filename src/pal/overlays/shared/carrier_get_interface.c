#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

s32 D_L01_00221C20 = 0;
s32 carrier_driver_interface = 0;
extern s32 carrier_interface[];
extern s32 carrier_interface_block;

/* Returns the data block for the given type and writes its size to *size; 0 for an unknown type. */
s32 *carrier_get_interface(s32 a0, s32 type, s32 *size) {
    switch (type) {
    case 0:
        *size = 4;
        return &D_L01_00221C20;
    case 0xB:
        *size = 0x10;
        return &carrier_driver_interface;
    case 0xE:
        *size = 0x1C;
        return carrier_interface;
    case 0xF:
        *size = 0x10;
        return &carrier_interface_block;
    }
    return 0;
}

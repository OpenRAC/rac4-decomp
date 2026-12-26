#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

s32 flyer_spawn_interface = 0;
s32 flyer_message_interface = 0;
s32 D_L01_00220D48 = 0;
extern s32 D_L01_003A0EE0[];

/* Returns the data block for the given type and writes its size to *size; 0 for an unknown type. */
s32 *flyer_get_interface(s32 unused, s32 type, s32 *size) {
    switch (type) {
    case 0:
        *size = 4;
        return &flyer_spawn_interface;
    case 0xD:
        *size = 4;
        return &flyer_message_interface;
    case 0xE:
        *size = 0x1C;
        return D_L01_003A0EE0;
    case 0xF:
        *size = 0x10;
        return &D_L01_00220D48;
    }
    return 0;
}

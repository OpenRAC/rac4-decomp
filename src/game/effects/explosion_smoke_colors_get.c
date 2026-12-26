#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 current_level;

/* Gets the two colors for an effect kind, and for most kinds also sets a flag. Kinds 3 and 4 use
   other colors in levels 0x29, 0x30 and 0x33. */
void explosion_smoke_colors_get(const u32 *kind, u32 *first, u32 *second, s32 *flag)
{
    switch (*kind) {
    case 0:
        *first = 0x00325C66;
        *second = 0x004C6C74;
        break;
    case 1:
        *first = 0x00325C66;
        *second = 0x004C6C74;
        *flag = 0;
        break;
    case 2:
        *first = 0x00325C66;
        *second = 0x004C6C74;
        *flag = 1;
        break;
    case 3:
        if (current_level == 0x29 || current_level == 0x33 || current_level == 0x30) {
            *first = 0x00F0EBEE;
            *second = 0x00F0EBEE;
        } else {
            *first = 0x005786AE;
            *second = 0x002E475C;
        }
        *flag = 0;
        break;
    case 4:
        if (current_level == 0x29 || current_level == 0x33 || current_level == 0x30) {
            *first = 0x00312B2A;
            *second = 0x00312B2A;
        } else {
            *first = 0x0015212B;
            *second = 0x00192834;
        }
        *flag = 0;
        break;
    }
}

#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 hero_pointers_short[];

/* Returns 1 when the object chain for slot player ends in a record with id 0x20AE, otherwise 0 */
s64 hero_is_in_hover_ship(s32 player) {
    u8 *ptr;
    s64 result;
    s32 t;

    result = 0;
    ptr = (u8 *)hero_pointers_short[player];
    if (ptr != 0) {
        ptr = *(u8 **)(ptr + 0x2EF4);
        if (ptr != 0) {
            ptr = *(u8 **)(ptr + 0x2B0);
            if (ptr != 0) {
                t = (*(s16 *)(ptr + 0xBC) == 0x20AE);
                result = t;
            }
        }
    }
    return result;
}

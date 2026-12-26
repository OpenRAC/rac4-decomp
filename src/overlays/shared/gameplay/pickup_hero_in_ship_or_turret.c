#include "common.h"
#include "names/levels.h"

// Return 1 when the +0x2B0 link of the object's +0x2EF4 item has type 0x263E or
// 0x20AE, otherwise 0.
int pickup_hero_in_ship_or_turret(int unused, unsigned char *object) {
    unsigned char *item;
    int result = 0;
    item = *(unsigned char **)(object + 0x2EF4);
    if (item != 0) {
        item = *(unsigned char **)(item + 0x2B0);
        if (item != 0) {
            int id = *(short *)(item + 0xBC);
            if (id == 0x263E || id == 0x20AE) result = 1;
        }
    }
    return result;
}

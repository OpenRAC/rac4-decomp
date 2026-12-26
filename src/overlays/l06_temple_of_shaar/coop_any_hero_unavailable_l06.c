/* cflags: */
/* C from the PAL source src/pal/overlays/l06_temple_of_shaar/coop_any_hero_unavailable_l06.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"

extern s32 hero_vehicle_is_wrecked(void *);
extern void *hero_list[];

// Returns 1 if one of the first ten entries of `hero_list` passes a kind test, else 0.
s32 coop_any_hero_unavailable_l06(void) {
    u8 *obj;
    s32 i;
    s32 kind;

    i = 0;
    obj = hero_list[0];
    while (i < 10) {
        if (obj != 0) {
            if (*(f32 *)(obj + 0x2E20) <= 0.0f) {
                return 1;
            }
            kind = *(s32 *)(obj + 0x25CC);
            if (kind == 0x39 || kind == 0x68 || kind == 0x6A || kind == 0x76 || kind == 0x7A || kind == 0x7B || kind == 0x7E || kind == 0x7F || kind == 0x94 || kind == 0x99) {
                return 1;
            }
            if (hero_vehicle_is_wrecked(obj) != 0) {
                return 1;
            }
        }
        i++;
        obj = hero_list[i];
    }
    return 0;
}

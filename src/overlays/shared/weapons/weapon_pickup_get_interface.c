#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void weapon_pickup_deactivate(void);
extern void weapon_pickup_activate(void);
void *weapon_pickup_activation_interface[2] = {(void *)weapon_pickup_deactivate, (void *)weapon_pickup_activate};

/* For selector 19, stores 12 in *size and returns the table of the weapon pickup's deactivate and
   activate handlers; otherwise returns 0. */
s32 weapon_pickup_get_interface(s32 unused, s32 selector, u32 *size) {
    if (selector == 19) {
        *size = 12;
        return (u32)weapon_pickup_activation_interface;
    }
    return 0;
}

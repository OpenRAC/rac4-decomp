#include "common.h"
#include "names/levels.h"

extern u8 *vehicle_find_mp_menu(void);

/* Returns the word at +4 of the current vehicle record, or 0 when there is none. */
s32 func_L41_004F7100(void) {
    u8 *vehicle;

    vehicle = vehicle_find_mp_menu();
    if (vehicle != NULL) {
        return *(s32 *)(vehicle + 4);
    }
    return 0;
}

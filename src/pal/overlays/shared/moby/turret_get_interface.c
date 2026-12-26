/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 */
#include "common.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

extern u8 turret_kind_0_interface_l05[24];
extern u8 turret_kind_6_interface_l05[208];
extern u8 turret_kind_20_interface_l05[8];
extern u8 turret_kind_19_interface_l05[12];

/* Return the selected dispatch table and its byte size. */
void *turret_get_interface(void *unused, s32 selector, s32 *size)
{
    switch (selector) {
    case 0:
        *size = sizeof(turret_kind_0_interface_l05);
        return turret_kind_0_interface_l05;
    case 6:
        *size = sizeof(turret_kind_6_interface_l05);
        return turret_kind_6_interface_l05;
    case 0x14:
        *size = sizeof(turret_kind_20_interface_l05);
        return turret_kind_20_interface_l05;
    case 0x13:
        *size = sizeof(turret_kind_19_interface_l05);
        return turret_kind_19_interface_l05;
    default:
        return NULL;
    }
}

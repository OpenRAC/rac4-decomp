#include "common.h"
#include "names/levels.h"
/* Update the two adjacent byte fields. */
void mp_menu_set_always_active(s8 *p, s32 value)
{
    p[0x531] = value;
    if (value == 1)
        p[0x530] = value;
}

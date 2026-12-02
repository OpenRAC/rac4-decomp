/* Not matching yet. SIZE ours 140 / disc 120.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00710238 nonmatching/pal/l00_multiplayer_menu/func_L00_00710238.c --diff
 */
#include "common.h"

#include "pal/menu_options.h"

/* Copy option flags to *value and the lowest set bit index to *bit (-1 if none). */
void func_L00_00710238(s32 index, s32 *value, s32 *bit)
{
    s32 flags = D_L00_004B7310[index].f08;
    s32 i;

    *value = flags;
    *bit = -1;
    if ((flags & 1) == 0) {
        for (i = 1; i < 32; i++) {
            long sample = (long)(unsigned)D_L00_004B7310[index].f08 >> i;
            if ((sample & 1) == 0)
                continue;
            *bit = i;
            break;
        }
    } else {
        *bit = 0;
    }
}

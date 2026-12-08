/* PAL SCES_532.85 near draft.
 * SIZE ours 108 / disc 120.
 * The improved variable-bit loop retains the shift and likely branch but keeps one field
 * pointer instead of rebuilding the table address. The bit-zero case also stores through a
 * shared tail. Requires a valid option index and writable result slots.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00710238 nonmatching/pal/l00_multiplayer_menu/func_L00_00710238.c --diff
 */
#include "common.h"

#include "pal/menu_options.h"

/* Copy option flags to *value and the lowest set bit index to *bit (-1 if none). */
void func_L00_00710238(s32 index, s32 *value, s32 *bit)
{
    s32 flags = D_L00_004B7310[index].f08;
    s32 i = 0;

    *value = flags;
    *bit = -1;
    if ((flags & 1) == 0) {
        while (++i < 32) {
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

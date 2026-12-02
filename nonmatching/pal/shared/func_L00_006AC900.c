/* cflags: -O2 -G8  */
/* PAL SCES_532.85. BYTES 53/128 (19 words). Retail moves the next slot load before the loop branch. Symbol bindings were checked in level 00 and vary across levels.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_006AC900 nonmatching/pal/shared/func_L00_006AC900.c --diff
 */
#include "common.h"
#include "pal/mask_state.h"

extern u8 *D_00343E78[];

// Finds the requested occurrence of a category among populated slots.
u8 *func_L00_006AC900(s32 category, s32 occurrence)
{
    u8 *categories;
    s32 index;
    u8 **slot;
    u8 *state = D_0021E070;
    u8 *current;

    if (state == NULL) return NULL;
    categories = state + 0x104;
    slot = D_00343E78;
    index = 0;
    current = *slot;
    for (;;) {
        if (current != NULL && categories[index] == category) {
            if (occurrence == 0) return D_00343E78[index];
            occurrence--;
        }
        index++;
        slot++;
        if (index >= 10) break;
        current = *slot;
    }
    return NULL;
}

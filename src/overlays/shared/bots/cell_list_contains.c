#include "common.h"
#include "names/levels.h"
/* Returns 1 when the cell is already in the list. */
s32 cell_list_contains(u8 *list, u16 cell)
{
    s32 i = 0;
    u16 *q;
    s32 n;
    if (list[0x91] != 0) {
        n = list[0x91];
        q = (u16 *)(list + 0x80);
        do {
            i++;
            if (*q == cell) {
                return 1;
            }
            q++;
        } while (i < n);
    }
    return 0;
}

#include "common.h"
#include "names/levels.h"
typedef struct {
    s32 a[8];
    s32 b[8];
    s32 c[8];
    s32 d[8];
    u16 e[8];
    u8 pad[1];
    u8 n;
} T;
/* Empties a cell list, filling its cell numbers with the none value 0x801. */
s32 cell_list_clear(T *list)
{
    s32 i;
    if (list == 0) {
        return 1;
    }
    for (i = 0; i < 8; i++) {
        list->a[i] = 0;
        list->b[i] = 0;
        list->c[i] = 0;
        list->d[i] = 0;
        list->e[i] = 0x801;
    }
    list->n = 0;
    return 1;
}

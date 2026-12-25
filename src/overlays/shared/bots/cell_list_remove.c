#include "common.h"
#include "names/levels.h"
typedef struct {
    f32 a[8];
    f32 b[8];
    u8 padc[0x20];
    f32 c[8];
    u16 e[8];
    u8 pad[1];
    u8 n;
} T;
/* Removes entry i from a cell list by shifting the later ones down; the third array is not
   shifted. Returns 1. */
s32 cell_list_remove(T *list, s32 index)
{
    s32 n;
    if (list == 0) {
        return 1;
    }
    if (index < 0) {
        return 1;
    }
    n = list->n;
    if (index >= n) {
        return 1;
    }
    n--;
    list->n = n;
    if (index < (n & 0xFF)) {
        do {
            list->a[index] = list->a[index + 1];
            list->b[index] = list->b[index + 1];
            list->c[index] = list->c[index + 1];
            list->e[index] = list->e[index + 1];
            index++;
        } while (index < list->n);
    }
    return 1;
}

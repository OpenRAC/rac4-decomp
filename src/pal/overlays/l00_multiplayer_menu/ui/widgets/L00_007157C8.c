#include "common.h"
typedef struct {
    u8 pad[0x60];
    int count;
    u8 gap[0x1400];
    u8 flags[68];
    int selected;
} Menu;

/* The caller supplies a nonnegative index and at most 68 entries. */
void func_L00_007157C8(Menu *p, int index) {
    if (index >= p->count)
        return;
    p->flags[index] = 1;
    if (p->selected != index)
        return;
    while (p->selected > 0) {
        p->selected--;
        if (!p->flags[p->selected])
            return;
    }
    while (p->selected < p->count - 1) {
        p->selected++;
        if (!p->flags[p->selected])
            return;
    }
    p->selected = -1;
}

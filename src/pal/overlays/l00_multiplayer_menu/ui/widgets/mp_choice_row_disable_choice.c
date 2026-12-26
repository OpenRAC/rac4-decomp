#include "common.h"
#include "names/pal/levels.h"
typedef struct {
    u8 pad[0x60];
    int count;
    u8 gap[0x1400];
    u8 flags[68];
    int selected;
} Menu;

/* The caller supplies a nonnegative index and at most 68 entries. */
void mp_choice_row_disable_choice(Menu *p, int index) {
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

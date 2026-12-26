#include "common.h"
#include "names/levels.h"

typedef struct Part Part;
typedef struct {
    u8 pad0[0x20];
    void (*setMode)(Part *, s32, s32);
} PartVt;
struct Part {
    u8 pad0[0x58];
    PartVt *vt;
};

typedef struct {
    u8 pad0[0xB0];
    Part *items[62];
} MpResultsItems;

/* Puts the headings and all ten rows of cells of the results table into state 2. */
void mp_results_reset_cells(MpResultsItems *menu) {
    s32 i;
    s32 j;

    menu->items[0]->vt->setMode(menu->items[0], 2, 0);
    menu->items[5]->vt->setMode(menu->items[5], 2, 0);
    for (j = 0; j < 5; j++) {
        menu->items[7 + j]->vt->setMode(menu->items[7 + j], 2, 0);
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 5; j++) {
            menu->items[12 + i * 5 + j]->vt->setMode(menu->items[12 + i * 5 + j], 2, 0);
        }
    }
}

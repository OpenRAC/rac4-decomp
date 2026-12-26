#include "common.h"
#include "names/pal/levels.h"

typedef struct Obj Obj;
typedef struct WidgetMethods {
    u8 pad0[0x20];
    void (*set)(Obj *, s32, s32);
} WidgetMethods;
struct Obj {
    u8 pad0[0x58];
    WidgetMethods *vt;
};

typedef struct Self {
    u8 pad0[0xB0];
    Obj *objs[62];
} Self;

/* Calls the state method with 2 on the results table's widgets (items 0, 5 and 17 to 61), which
   probably hides them. */
void match_results_menu_hide_table(Self *menu) {
    s32 i;
    s32 j;
    s32 k;

    menu->objs[0]->vt->set(menu->objs[0], 2, 0);
    menu->objs[5]->vt->set(menu->objs[5], 2, 0);
    for (j = 0; j < 5; j++) {
        menu->objs[j + 17]->vt->set(menu->objs[j + 17], 2, 0);
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            menu->objs[i * 4 + 22 + j]->vt->set(menu->objs[i * 4 + 22 + j], 2, 0);
        }
    }
}

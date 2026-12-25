/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **func_01EF3654(s32);
extern void **ui_list_box_factory_instance;
extern s32 D_00171018[];

/* Returns the single list box factory, creating it on first use. */
void **ui_list_box_factory_get(void) {
    void **factory;

    if (ui_list_box_factory_instance == NULL) {
        factory = func_01EF3654(4);
        *factory = D_00171018;
        ui_list_box_factory_instance = factory;
    }
    return ui_list_box_factory_instance;
}

/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **ui_list_box_factory_instance;
extern s32 ui_list_box_factory_vtable[];

/* Returns the single list box factory, creating it on first use. */
void **ui_list_box_factory_get(void) {
    void **factory;

    if (ui_list_box_factory_instance == NULL) {
        factory = ui_tag_module_alloc(4);
        *factory = ui_list_box_factory_vtable;
        ui_list_box_factory_instance = factory;
    }
    return ui_list_box_factory_instance;
}

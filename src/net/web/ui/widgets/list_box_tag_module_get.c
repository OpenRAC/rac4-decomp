/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **list_box_tag_factory_instance;
extern s32 list_box_tag_module_vtable[];

/* Returns the single 4-byte factory object with the virtual table `list_box_tag_module_vtable`, creating it in
   `list_box_tag_factory_instance` on first use. */
void **list_box_tag_module_get(void) {
    void **factory;

    if (list_box_tag_factory_instance == NULL) {
        factory = ui_tag_module_alloc(4);
        *factory = list_box_tag_module_vtable;
        list_box_tag_factory_instance = factory;
    }
    return list_box_tag_factory_instance;
}

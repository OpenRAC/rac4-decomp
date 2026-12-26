/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **page_id_tag_factory_instance;
extern s32 page_id_tag_module_vtable[];

/* Returns the single 4-byte factory object with the virtual table `page_id_tag_module_vtable`, creating it in
   `page_id_tag_factory_instance` on first use. */
void **page_id_tag_module_get(void) {
    void **factory;

    if (page_id_tag_factory_instance == NULL) {
        factory = ui_tag_module_alloc(4);
        *factory = page_id_tag_module_vtable;
        page_id_tag_factory_instance = factory;
    }
    return page_id_tag_factory_instance;
}

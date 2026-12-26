/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **popup_tag_factory_instance;
extern s32 popup_tag_module_vtable[];

/* Returns the single 4-byte factory object with the virtual table `popup_tag_module_vtable`, creating it in
   `popup_tag_factory_instance` on first use. */
void **popup_tag_module_get(void) {
    void **factory;

    if (popup_tag_factory_instance == NULL) {
        factory = ui_tag_module_alloc(4);
        *factory = popup_tag_module_vtable;
        popup_tag_factory_instance = factory;
    }
    return popup_tag_factory_instance;
}

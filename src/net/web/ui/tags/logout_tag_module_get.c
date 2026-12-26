/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **logout_tag_factory_instance;
extern s32 logout_tag_module_vtable[];

/* Returns the single 4-byte factory object with the virtual table `logout_tag_module_vtable`, creating it in
   `logout_tag_factory_instance` on first use. */
void **logout_tag_module_get(void) {
    void **factory;

    if (logout_tag_factory_instance == NULL) {
        factory = ui_tag_module_alloc(4);
        *factory = logout_tag_module_vtable;
        logout_tag_factory_instance = factory;
    }
    return logout_tag_factory_instance;
}

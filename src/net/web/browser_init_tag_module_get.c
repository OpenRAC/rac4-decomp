/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **browser_init_tag_factory_instance;
extern s32 browser_init_tag_module_vtable[];

/* Returns the single factory of the 0xB4-byte widget, creating it on first use. */
void **browser_init_tag_module_get(void) {
    void **factory;

    if (browser_init_tag_factory_instance == NULL) {
        factory = ui_tag_module_alloc(4);
        *factory = browser_init_tag_module_vtable;
        browser_init_tag_factory_instance = factory;
    }
    return browser_init_tag_factory_instance;
}

/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **form_tag_module;
extern s32 form_tag_module_vtable[];

/* Returns the single form tag module, creating it on first use. */
void **form_tag_module_get(void) {
    void **module;

    if (form_tag_module == NULL) {
        module = ui_tag_module_alloc(8);
        *module = form_tag_module_vtable;
        form_tag_module = module;
    }
    return form_tag_module;
}

/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **checkbox_input_tag_module;
extern s32 checkbox_input_tag_module_vtable[];

/* Returns the single checkbox input tag module, creating it on first use. */
void **checkbox_input_tag_module_get(void) {
    void **module;

    if (checkbox_input_tag_module == NULL) {
        module = ui_tag_module_alloc(4);
        *module = checkbox_input_tag_module_vtable;
        checkbox_input_tag_module = module;
    }
    return checkbox_input_tag_module;
}

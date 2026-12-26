/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **text_area_tag_module;
extern s32 text_area_tag_module_vtable[];

/* Returns the single text area tag module, creating it on first use. */
void **text_area_tag_module_get(void) {
    void **module;

    if (text_area_tag_module == NULL) {
        module = ui_tag_module_alloc(4);
        *module = text_area_tag_module_vtable;
        text_area_tag_module = module;
    }
    return text_area_tag_module;
}

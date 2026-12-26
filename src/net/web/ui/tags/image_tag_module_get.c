/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **image_tag_module;
extern s32 image_tag_module_vtable[];

/* Returns the single image tag module, creating it on first use. */
void **image_tag_module_get(void) {
    void **module;

    if (image_tag_module == NULL) {
        module = ui_tag_module_alloc(4);
        *module = image_tag_module_vtable;
        image_tag_module = module;
    }
    return image_tag_module;
}

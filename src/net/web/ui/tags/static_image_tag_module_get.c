/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **static_image_tag_module;
extern s32 static_image_tag_module_vtable[];

/* Returns the single static image tag module, creating it on first use. */
void **static_image_tag_module_get(void) {
    void **module;

    if (static_image_tag_module == NULL) {
        module = ui_tag_module_alloc(4);
        *module = static_image_tag_module_vtable;
        static_image_tag_module = module;
    }
    return static_image_tag_module;
}

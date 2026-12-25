/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **func_01EF3654(s32);
extern void **image_tag_module;
extern s32 D_001703E8[];

/* Returns the single image tag module, creating it on first use. */
void **image_tag_module_get(void) {
    void **module;

    if (image_tag_module == NULL) {
        module = func_01EF3654(4);
        *module = D_001703E8;
        image_tag_module = module;
    }
    return image_tag_module;
}

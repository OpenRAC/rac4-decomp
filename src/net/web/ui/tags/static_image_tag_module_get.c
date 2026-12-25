/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **func_01EF3654(s32);
extern void **static_image_tag_module;
extern s32 D_00170478[];

/* Returns the single static image tag module, creating it on first use. */
void **static_image_tag_module_get(void) {
    void **module;

    if (static_image_tag_module == NULL) {
        module = func_01EF3654(4);
        *module = D_00170478;
        static_image_tag_module = module;
    }
    return static_image_tag_module;
}

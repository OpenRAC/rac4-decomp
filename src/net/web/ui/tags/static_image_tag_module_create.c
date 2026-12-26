/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void static_image_tag_init(void *, s32, s32);
extern char str_static_image_tag_module_cpp[];
/* Allocates a 0x170-byte static image tag, builds it from the node and returns it through the
   third argument; asserts that the required arguments are given. */
void static_image_tag_module_create(s32 arg0, s32 node, void **out_tag, s32 arg3, s32 arg4) {
    void *tag;
    if (arg3 == 0 || node == 0) {
        assert_fail(str_static_image_tag_module_cpp, 0x1F);
    }
    tag = ui_widget_alloc(0x170);
    static_image_tag_init(tag, node, arg4);
    *out_tag = tag;
}

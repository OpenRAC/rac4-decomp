/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern void *ui_widget_alloc(s32);
extern void form_tag_init(void *, s32, s32);
extern char str_form_tag_module_cpp[];
/* Allocates a 0x69EC-byte form tag, builds it from the node and returns it through the third
   argument; asserts that the required arguments are given. */
void form_tag_module_create(s32 arg0, s32 node, void **out_tag, s32 arg3, s32 arg4) {
    void *tag;
    if (node == 0 || arg3 == 0 || arg4 == 0) {
        assert_fail(str_form_tag_module_cpp, 0x1E);
    }
    tag = ui_widget_alloc(0x69EC);
    form_tag_init(tag, node, arg4);
    *out_tag = tag;
}

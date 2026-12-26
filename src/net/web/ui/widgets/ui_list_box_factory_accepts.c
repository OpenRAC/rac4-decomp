/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_generic_list_box_tag_module_cpp[];
extern u8 str_generic_listbox[];
extern s32 xml_node_type(s32);
extern void assert_fail(const u8 *, s32);
extern void *xml_node_name(s32);
extern s32 libc_strcmp(void *, const u8 *);

/* Returns 1 when the XML element `node` has the list box tag. */
s32 ui_list_box_factory_accepts(s32 arg0, s32 node)
{
    if (xml_node_type(node) != 1) {
        assert_fail(str_generic_list_box_tag_module_cpp, 0x14);
    }
    return libc_strcmp(xml_node_name(node), str_generic_listbox) == 0;
}

/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 xml_node_next(s32 *arg0);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern void assert_fail(const char *, s32);
extern char str_tag_utils_cpp[];

/* Returns the first child of a markup element whose tag name equals the given one, or 0. */
s32 xml_find_child(s32 element, s32 tag_name) {
    s32 child;
    s32 not_found;

    if (element == 0) {
        assert_fail(str_tag_utils_cpp, 0x149);
    }
    child = 0;
    if (xml_node_has_children(element) != 0) {
        child = xml_node_first_child(element);
    }
    not_found = 0;
    while (child != 0) {
        if (xml_node_name(child) != 0 && libc_strcmp(tag_name, xml_node_name(child)) == 0) {
            return child;
        }
        child = xml_node_next(child);
    }
    return not_found;
}

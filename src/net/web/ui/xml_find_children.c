/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_strncmp(char *, char *, s32);
extern s32 xml_node_next(s32 *arg0);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_tag_utils_cpp[];

/* Collects up to max children of a markup element with the given tag name into an array and
   returns how many were stored; asserts when there are more. */
s32 xml_find_children(s32 element, char *tag_name, s32 *children, s32 max) {
    s32 count;
    s32 has_children;

    if (element == 0) {
        assert_fail(str_tag_utils_cpp, 0x161);
    }
    if (children == 0) {
        assert_fail(str_tag_utils_cpp, 0x162);
    }
    if (max <= 0) {
        assert_fail(str_tag_utils_cpp, 0x163);
    }
    libc_memset(children, 0, max * 4);
    has_children = xml_node_has_children((void *)element);
    if (has_children != 0) {
        count = 0;
        for (element = xml_node_first_child((void *)element); element != 0; element = xml_node_next((s32 *)element)) {
            if (xml_node_name((void *)element) != 0 && libc_strncmp(tag_name, (char *)xml_node_name((void *)element), 0x100) == 0) {
                if (count < max) {
                    *children = element;
                }
                children++;
                count++;
            }
        }
        if (max < count) {
            assert_fail(str_tag_utils_cpp, 0x186);
            return max;
        }
        return count;
    }
    return has_children;
}

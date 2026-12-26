/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct LoginTagModule {
    u8 pad0[0x4];
    s32 f4;
} LoginTagModule;

extern void assert_fail(char *arg0, s32 arg1);
extern s32 xml_node_name(void *arg0);
extern s32 libc_strcmp(void *, const u8 *);
extern s32 xml_find_child(s32 arg0, s32 arg1);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_value(void *arg0);
extern char str_login_tag_module_cpp[];
extern u8 str_login_2[];
extern char str_status[];
extern char str_message[];
extern u8 *account_login_status_names[];
extern s32 login_tag_result_index;

// Asserts the node type name, walks two child keys (asserting and returning when one is missing), then compares the child's name with the two strings of `account_login_status_names`; on a hit sets self->f4 = 1 and stores the index in `login_tag_result_index`.
void login_tag_module_parse_response(LoginTagModule *self, s32 node) {
    s32 child;
    s32 name;
    s32 i;
    u8 **tbl;

    if (libc_strcmp((void *)xml_node_name((void *)node), str_login_2) != 0) {
        assert_fail(str_login_tag_module_cpp, 0x39);
    }
    child = xml_find_child(node, (s32)str_status);
    if (child == 0) {
        assert_fail(str_login_tag_module_cpp, 0x40);
        return;
    }
    child = xml_find_child(child, (s32)str_message);
    if (child == 0) {
        assert_fail(str_login_tag_module_cpp, 0x49);
        return;
    }
    name = xml_node_value((void *)xml_node_first_child((void *)child));
    i = 0;
    tbl = account_login_status_names;
    while (i < 2) {
        if (name != 0 && libc_strcmp((void *)name, *tbl) == 0) {
            self->f4 = 1;
            login_tag_result_index = i;
            break;
        }
        tbl++;
        i++;
    }
}

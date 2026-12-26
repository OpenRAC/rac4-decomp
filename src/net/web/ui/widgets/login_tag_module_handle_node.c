/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern void login_tag_module_parse_response(void *a0, void *a1, void *a2, void *a3);
extern void login_tag_module_send_request(void *a0, s32 arg1, void *arg2, s32 arg3, void *arg4);
extern u8 str_action_2[];

/* Dispatches to one of two handlers depending on a lookup result. */
void login_tag_module_handle_node(void *arg0, void *node, s32 arg2, void *arg3, void *arg4) {
    s32 v;

    v = xml_node_attribute(node, str_action_2);
    if (v != 0) {
        login_tag_module_send_request(arg0, (s32)node, arg3, v, arg4);
    } else {
        login_tag_module_parse_response(arg0, node, arg3, arg4);
    }
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_atoi(s32 a0);
extern s32 xml_node_next(s32 *arg0);
extern s32 xml_node_first_element(s32 a0);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_attribute(s32, void *);
extern s32 xml_node_name(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern void web_page_queue_download(s32 a0, void *a1, s32 *a2);
extern void web_set_string(void *a0, s32 a1);
extern void web_request_construct(char *arg0);
extern void web_request_destruct(void *arg0, s32 arg1);
extern s32 web_request_set_url(s32 a0, s32 a1);
extern void web_request_set_callback(u8 *a0, s32 a1);
extern void web_request_set_kind(void *arg0, s32 arg1);
extern void web_request_set_skip_pending(u8 *a0);
extern void web_request_set_user_name_length(void *arg0, s32 arg1);
extern s32 web_request_set_user_name_field(u8 *a0, s32 a1);
extern s32 web_request_set_account_id_field(u8 *a0, s32 a1);
extern void assert_fail(const char *, s32);
extern void web_page_on_xml_message_response(void);
extern u8 str_login_tag_module_cpp[];
extern u8 str_ipaddress_2[];
extern u8 str_user_name[];
extern u8 str_max_length_3[];
extern u8 str_name_13[];
extern u8 str_account_id[];

/* Builds a 0x268-byte table from the arg2 source, then fills the output record at arg4 with 3 and the count. */
void login_tag_module_send_request(void *a0, s32 node, void *arg2, s32 arg3, void *arg4) {
    u8 buf[0x268];
    s32 sp270;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    web_request_construct(buf);
    libc_memset(buf, 0, 0x268);
    web_request_set_url((s32)buf, arg3);
    web_request_set_kind(buf, 1);
    web_request_set_skip_pending(buf);
    web_request_set_callback(buf, (s32)web_page_on_xml_message_response);
    temp_v0 = xml_node_attribute(node, str_ipaddress_2);
    if (temp_v0 != 0) {
        web_set_string(str_ipaddress_2, temp_v0);
    } else {
        assert_fail(str_login_tag_module_cpp, 0x77);
    }
    if (xml_node_has_children(node) != 0) {
        node = xml_node_next((s32 *)(s32)xml_node_first_child(node));
    }
    while (xml_node_name(node) != 0) {
        if (libc_strcmp(str_user_name, (const u8 *)xml_node_name(node)) == 0) {
            temp_v0_2 = xml_node_attribute(node, str_max_length_3);
            if (temp_v0_2 == 0) {
                assert_fail(str_login_tag_module_cpp, 0x87);
            }
            web_request_set_user_name_length(buf, libc_atoi(temp_v0_2));
            temp_v0_3 = xml_node_attribute(node, str_name_13);
            if (temp_v0_3 == 0) {
                assert_fail(str_login_tag_module_cpp, 0x8A);
            }
            web_request_set_user_name_field(buf, temp_v0_3);
        } else if (libc_strcmp(str_account_id, (const u8 *)xml_node_name(node)) == 0) {
            web_request_set_account_id_field(buf, xml_node_attribute(node, str_name_13));
        }
        node = xml_node_first_element(node);
    }
    web_page_queue_download(*(s32 *)((u8 *)arg2 + 0x14), buf, &sp270);
    *(s32 *)arg4 = 3;
    *(s32 *)((u8 *)arg4 + 0x8) = 1;
    *(s32 *)((u8 *)arg4 + 0xC) = sp270;
    web_request_destruct(buf, 2);
}

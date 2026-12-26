/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *) __attribute__((pure));
extern s32 xml_node_next(s32);
extern s32 xml_node_first_child(s32);
extern char *xml_node_name(s32);
extern char *xml_node_value(s32);
extern void assert_fail(char *, s32);
extern char ui_form_handler_file_name[];
extern char str_status_2[];
extern char str_message_2[];
extern char *game_create_status_names[];

/* Reads a node's child list, finds the one with the wanted name and returns which of 23 known values it holds (1 by default). */
s32 ui_form_handler_parse_status(s32 arg0, s32 node)
{
    s32 result = 1;
    s32 i;
    char *value;

    if (node == 0 || libc_strcmp(str_status_2, xml_node_name(node)) != 0) {
        assert_fail(ui_form_handler_file_name, 0xD3);
    }
    for (node = xml_node_first_child(node); node != 0; node = xml_node_next(node)) {
        if (xml_node_name(node) != 0 && libc_strcmp(str_message_2, xml_node_name(node)) == 0) {
            break;
        }
    }
    if (node == 0 || libc_strcmp(str_message_2, xml_node_name(node)) != 0) {
        assert_fail(ui_form_handler_file_name, 0xDF);
    }
    if (node != 0) {
        value = xml_node_value(xml_node_first_child(node));
        for (i = 0; i < 0x17; i++) {
            if (value != 0 && libc_strcmp(value, game_create_status_names[i]) == 0) {
                result = i;
                break;
            }
        }
    }
    return result;
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_next(s32 *arg0);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern s32 ui_table_layout_rows(void *);
extern s32 ui_table_parse_rows(void *, s32);
extern s32 ui_table_parse_columns(void *, s32);
extern s32 ui_table_layout_columns(void *);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_grid_tag_cpp[];
extern char str_rows[];
extern char str_columns[];

/* Walk the entries of a list and dispatch on each entry's name. */
s32 ui_table_parse_elements(char *arg0) {
    s32 e;
    char *name;

    if (xml_node_has_children(*(void **)arg0) == 0) {
        assert_fail(str_grid_tag_cpp, 0x3F0);
    }
    e = xml_node_first_child(*(void **)arg0);
    while (e != 0) {
        name = (char *)xml_node_name((void *)e);
        if (name != 0) {
            if (libc_strcmp(name, str_rows) == 0) {
                if (*(s32 *)(arg0 + 0xC4) > 0 || *(s32 *)(arg0 + 0xC0) > 0) {
                    ui_table_parse_rows(arg0, e);
                }
            } else if (libc_strcmp(name, str_columns) == 0) {
                ui_table_parse_columns(arg0, e);
            } else {
                assert_fail(str_grid_tag_cpp, 0x409);
            }
        }
        e = xml_node_next((s32 *)e);
    }
    ui_table_layout_rows(arg0);
    ui_table_layout_columns(arg0);
    return 1;
}

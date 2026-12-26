/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_get_manager(void);
extern s32 web_get_heap(void);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern void assert_fail(const char *, s32);
extern s32 func_01F0C194();
extern s32 str_set_variable_tag_cpp[];
extern s32 str_ttyserver_name[];
extern s32 str_ttyserver_port[];

/* Reads two attributes from the element and, when both are present, passes them to
   func_01F0C194. */
void set_variable_tag_read_tty_server(s32 *widget) {
    s32 first;
    s32 second;
    s32 found;

    if (web_get_manager() == 0) {
        assert_fail((const char *)str_set_variable_tag_cpp, 0xB5);
    }
    first = 0;
    second = -1;
    found = ui_read_string_attribute(*widget, str_ttyserver_name, &first);
    ui_read_int_attribute(*widget, (s32)str_ttyserver_port, &second);
    if (found != 0 && second != -1) {
        if (web_get_manager() == 0) {
            assert_fail((const char *)str_set_variable_tag_cpp, 0xCB);
        }
        func_01F0C194(web_get_heap(), first, second);
    }
}

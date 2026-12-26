/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void web_page_reset();
extern void web_page_release_element_lists(s32 arg0);
extern s32 web_get_manager(void);
extern void url_history_clear();
extern void assert_fail(char *arg0, s32 arg1);
extern u8 str_cpage_cpp[];

// Check the caller owns the object, clear its field 0x3A30, reset its sub-object and finish setup.
s32 web_page_close(u8 *arg0) {
    if ((s32)arg0 != *(s32 *)(web_get_manager() + 0xA8)) {
        assert_fail((char *)str_cpage_cpp, 0x9AB);
    }
    *(s32 *)(arg0 + 0x3A30) = 0;
    url_history_clear(arg0 + 0x3AD8);
    web_page_release_element_lists((s32)arg0);
    web_page_reset(arg0, 0);
    return 1;
}

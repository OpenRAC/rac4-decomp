/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_get_heap(void);
extern void *func_01EF04A4(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);
extern char ui_form_handler_file_name[];
/* Allocates `size` bytes from the UI heap; asserts on failure. */
void *func_01F0A63C(s32 size) {
    void *block = func_01EF04A4(web_get_heap(), size, 0, 0xB6, ui_form_handler_file_name);
    if (block == NULL) {
        assert_fail(ui_form_handler_file_name, 0xB9);
    }
    return block;
}

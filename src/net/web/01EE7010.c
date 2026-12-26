/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_cpage_cpp[];

extern void web_page_build_alt_document(s32, s32, s32, s32, void *);
extern void func_01F07F20(void **a0);
extern void xml_message_handler_destruct(void **arg0, s32 arg1);
extern void assert_fail(const char *, s32);

/* Builds a temporary body object (constructed by func_01F07F20), sends the page's request with
   it and destroys it. Asserts that the page is not null. */
void func_01EE7010(s32 arg0, s32 arg1, s32 arg2, s32 page)
{
    u8 body[0x10];

    if (page == 0) {
        assert_fail(str_cpage_cpp, 0x3CB);
    }
    func_01F07F20((void **)body);
    web_page_build_alt_document(page, arg0, arg1, arg2, body);
    xml_message_handler_destruct((void **)body, 2);
}

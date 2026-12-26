/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 x[4]; } Type1;
extern void assert_fail(void *, s32);
extern void func_01F07E5C(Type1 *);
extern void func_01F07E8C(Type1 *, s32);
extern void web_page_build_from_document(s32, s32, s32, s32, Type1 *, s32);
extern char str_cpage_cpp[];
/* Builds a temporary body object (constructed by func_01F07E5C), sends the page's request with
   it and destroys it. Asserts that the page is not null. */
void func_01EE6F78(s32 arg0, s32 arg1, s32 arg2, s32 page, s32 arg4) {
    Type1 body;
    if (page == 0) {
        assert_fail(str_cpage_cpp, 0x3B8);
    }
    func_01F07E5C(&body);
    web_page_build_from_document(page, arg0, arg1, arg2, &body, arg4);
    func_01F07E8C(&body, 2);
}

/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 element;
    char _p4[0x7C];
    void **context;
} FormTag;
extern void assert_fail(void *, s32);
extern char str_form_tag_cpp[];
/* Only asserts that the form has a drawer and data; probably its draw method, which shows
   nothing. */
void form_tag_draw(FormTag *form) {
    if (*form->context == NULL) {
        assert_fail(str_form_tag_cpp, 0xB0);
    }
    if (form->element == 0) {
        assert_fail(str_form_tag_cpp, 0xB1);
    }
}

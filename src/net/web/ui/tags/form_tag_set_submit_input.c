/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct FormTag FormTag;
struct FormTag {
    char _p0[0x66E4];
    s32 submit_input;
};

s32 assert_fail(void *, s32);
extern s32 str_form_tag_cpp[];

/* Stores a pointer in the form at +0x66E4; asserts if it is null or one is already stored. */
void form_tag_set_submit_input(FormTag *form, s32 arg1) {
    if (arg1 == 0) {
        assert_fail(str_form_tag_cpp, 0x125);
    }
    if (form->submit_input != 0) {
        assert_fail(str_form_tag_cpp, 0x12C);
        return;
    }
    form->submit_input = arg1;
}

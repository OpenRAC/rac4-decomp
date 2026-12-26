/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SubmitInputTag SubmitInputTag;
struct SubmitInputTag {
    char _p0[0x154];
    s32 form;
};

s32 form_tag_set_submit_input(s32, void *);
s32 submit_input_tag_find_form();
s32 assert_fail(void *, s32);
extern s32 str_submit_input_tag_cpp[];

/* Looks up a widget with `submit_input_tag_find_form` and stores it at +0x154. */
void submit_input_tag_join_form(SubmitInputTag *self) {
    s32 temp_v0;

    temp_v0 = submit_input_tag_find_form();
    self->form = temp_v0;
    if (temp_v0 == 0) {
        assert_fail(str_submit_input_tag_cpp, 0xD1);
    }
    form_tag_set_submit_input(self->form, self);
}

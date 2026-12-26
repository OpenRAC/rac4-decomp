/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RadioInputTag RadioInputTag;
struct RadioInputTag {
    char _p0[0x18C];
    s32 form;
};

s32 radio_input_tag_find_form();
s32 form_tag_join_radio_group(s32, void *);
s32 assert_fail(void *, s32);
extern s32 str_radio_input_tag_cpp[];

/* Finds the radio input's enclosing form, stores it in the tag and adds the tag to the form's
   group of its name. */
void radio_input_tag_join_form(RadioInputTag *tag) {
    s32 form;

    form = radio_input_tag_find_form();
    tag->form = form;
    if (form == 0) {
        assert_fail(str_radio_input_tag_cpp, 0xDD);
    }
    form_tag_join_radio_group(tag->form, tag);
}

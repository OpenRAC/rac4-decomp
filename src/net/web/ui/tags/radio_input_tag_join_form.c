/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x18C];
    s32 f18C;
};

s32 radio_input_tag_find_form();
s32 func_01EFEBA8(s32, void *);
s32 assert_fail(void *, s32);
extern s32 D_0019D858[];

/* Finds the radio input's enclosing form, stores it in the tag and adds the tag to the form's
   group of its name. */
void radio_input_tag_join_form(Type1 *tag) {
    s32 form;

    form = radio_input_tag_find_form();
    tag->f18C = form;
    if (form == 0) {
        assert_fail(D_0019D858, 0xDD);
    }
    func_01EFEBA8(tag->f18C, tag);
}

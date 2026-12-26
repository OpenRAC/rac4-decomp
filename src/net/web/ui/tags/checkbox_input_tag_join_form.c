/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "network_diagnostic.h"
#include "network_registration.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *checkbox_input_tag_find_form(s32, s32 *, void **);
extern char str_checkbox_input_tag_cpp[];

/* Finds the checkbox's enclosing form, stores it in the tag and adds the tag to it; asserts if
   there is none. */
void checkbox_input_tag_join_form(NetworkRegistrantB8 *tag, s32 *node, void **forms)
{
    tag->registry = checkbox_input_tag_find_form((s32)tag, node, forms);
    if (tag->registry == NULL)
        assert_fail(str_checkbox_input_tag_cpp, 0xDD);
    form_tag_add_checkbox(tag->registry, tag);
}

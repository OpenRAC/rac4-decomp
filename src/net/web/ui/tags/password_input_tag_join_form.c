/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "network_registration.h"
#include "names/net.h"

extern void *text_input_tag_find_form(s32, void *, void **);

/* Finds the password input's enclosing form, stores it in the tag and adds the tag to it. */
void password_input_tag_join_form(NetworkRegistrantC0 *tag, void *node, void **forms)
{
    NetworkRegistry *form;

    form = text_input_tag_find_form((s32)tag, node, forms);
    tag->registry = form;
    if (form != NULL)
        form_tag_add_password_input(form, tag);
}

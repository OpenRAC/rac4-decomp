/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "network_registration.h"
#include "names/net.h"

void *select_tag_find_form(s32, s32 *, void **);

/* Finds the select tag's enclosing form, stores it in the tag and adds the tag to it. */
void select_tag_join_form(NetworkRegistrantC8 *tag, s32 *node, void **forms) {
    NetworkRegistry *form;

    form = select_tag_find_form((s32)tag, node, forms);
    tag->registry = form;
    if (form != NULL) {
        form_tag_add_select(form, tag);
    }
}

/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "network_registration.h"
#include "names/net.h"

void *text_area_tag_find_form(void *, void *, void **);

/* Finds the text area's enclosing form, stores it in the tag and adds the tag to it. */
void text_area_tag_join_form(NetworkRegistrantCC *tag, void *node, void **forms)
{
    NetworkRegistry *form;

    form = text_area_tag_find_form(tag, node, forms);
    tag->registry = form;
    if (form != NULL) {
        form_tag_add_text_area(form, tag);
    }
}

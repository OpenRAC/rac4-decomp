/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "network_diagnostic.h"
#include "network_registration.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Obj Obj;

Obj *hidden_input_tag_find_form(s32, s32 *, Obj **);
extern s32 str_hidden_input_tag_cpp[];

/* Looks up the widget named by the node and stores it at +0xC4 as its registry. */
void hidden_input_tag_join_form(void *widget, s32 key, s32 entries)
{
    NetworkRegistrantC4 *object = widget;

    object->registry = (NetworkRegistry *)hidden_input_tag_find_form((s32)object, (s32 *)key, (Obj **)entries);
    if (object->registry == NULL) {
        assert_fail((char *)str_hidden_input_tag_cpp, 0x8D);
    }
    form_tag_add_hidden_input(object->registry, object);
}

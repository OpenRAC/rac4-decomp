/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* checks the two links of the object at self, runs its hooks for the flags at 0x98 and 0x9C, then returns 1 */
extern u32 web_input_get_action(s32, s32, s32);
extern void assert_fail(const char *, s32);
extern char str_text_editable_tag_cpp[];

typedef struct TextEditableTag TextEditableTag;
typedef struct { char _p0[0x68]; void (*f68)(TextEditableTag *, s32); void (*scroll)(TextEditableTag *, s8); } TextEditableTagVtable;
struct TextEditableTag { s32 xml_node; char _p4[0x7C]; s32 *context; char _p84[0x14]; s32 f98; s32 is_scrollable; char _pA0[0x10]; TextEditableTagVtable *vt; };

/* Runs the widget's hooks at +0x68 and +0x6C for the input events enabled by the flags at +0x98
   and +0x9C. Returns 1. */
s32 text_editable_tag_handle_input(TextEditableTag *self, s32 arg1) {
    s32 input;
    u32 var_a1;

    input = self->context[1];
    if (self->xml_node == 0) {
        assert_fail(str_text_editable_tag_cpp, 0xA);
    }
    if (input == 0) {
        assert_fail(str_text_editable_tag_cpp, 0xB);
    }
    if (arg1 == 0) {
        assert_fail(str_text_editable_tag_cpp, 0xC);
    }
    if (self->f98 != 0) {
        self->vt->f68(self, input);
    }
    if ((self->is_scrollable != 0) && (((var_a1 = web_input_get_action(input, 0x11, 4)) != 0) || ((var_a1 = web_input_get_action(input, 0x11, 5)) != 0))) {
        self->vt->scroll(self, var_a1);
    }
    return 1;
}

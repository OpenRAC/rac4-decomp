/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HiddenInputTag HiddenInputTag;
struct HiddenInputTag {
    s32 xml_node;
    char _p4[0xAC];
    void *vtable;
    char _pB4[0x104];
    s32 submit_as_encrypted;
};

s32 xml_node_parent(s32);
s32 xml_node_attribute(s32, void *);
s32 ui_read_bool_attribute(s32, void *, void *);
void ui_widget_init(void *, s32, s32);
void hidden_input_tag_set_defaults(void *);
void hidden_input_tag_set_value(void *, s32);
void hidden_input_tag_join_form(void *, s32, s32);
void assert_fail(void *, s32);
extern s32 hidden_input_tag_vtable[];
extern s32 str_value_6[];
extern s32 str_hidden_input_tag_cpp[];
extern s32 str_submit_as_encrypted_6[];

/* Constructs a widget from its XML node: reads two attributes, one of them into +0x1B8 (0 when
   absent), and looks up its registry. */
void hidden_input_tag_init(HiddenInputTag *self, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;

    ui_widget_init(self, arg1, arg3);
    self->vtable = hidden_input_tag_vtable;
    hidden_input_tag_set_defaults(self);
    temp_v0 = xml_node_attribute(self->xml_node, str_value_6);
    if (temp_v0 != 0) {
        hidden_input_tag_set_value(self, temp_v0);
    } else {
        assert_fail(str_hidden_input_tag_cpp, 0x2F);
    }
    if (ui_read_bool_attribute(self->xml_node, str_submit_as_encrypted_6, (void *)((u8 *)self + 0x1B8)) == 0) {
        self->submit_as_encrypted = 0;
    }
    hidden_input_tag_join_form(self, xml_node_parent(self->xml_node), arg2);
}

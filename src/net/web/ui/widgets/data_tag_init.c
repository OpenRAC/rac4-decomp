/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DataTag DataTag;
struct DataTag {
    char _p0[0xB0];
    void *vtable;
    s32 data_type;
};

void ui_widget_init(void *);
void data_tag_set_defaults(DataTag *);
s32 data_tag_parse_variable(DataTag *, s32);
s32 data_tag_parse_source(DataTag *, s32);
s32 data_tag_parse_type(DataTag *, s32, void *, s32 *);
void assert_fail(char *, s32);
extern void *data_tag_vtable[];
extern s32 str_data_type[];
extern s32 str_data_tag_cpp[];

/* Constructs a widget from an XML node: reads its option attribute and parses the matching
   settings (0 and 1 one way, 2 another), asserting on anything else. */
void data_tag_init(DataTag *self, s32 flag) {
    ui_widget_init(self);
    self->vtable = data_tag_vtable;
    data_tag_set_defaults(self);
    data_tag_parse_type(self, flag, str_data_type, &self->data_type);
    switch (self->data_type) {
    case 0:
    case 1:
        data_tag_parse_variable(self, flag);
        break;
    case 2:
        data_tag_parse_source(self, flag);
        break;
    default:
        assert_fail((char *)str_data_tag_cpp, 0x32);
        break;
    }
}

/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
};

s32 web_get_heap();
s32 func_01EF0550(s32, s32);

/* Frees the name and value strings of a form field. */
void ui_form_field_free(Type1 *field) {
    s32 temp_a0;
    s32 value;
    s32 heap;
    s32 name;

    heap = web_get_heap();
    name = field->f0;
    temp_a0 = heap;
    if (name != 0) {
        func_01EF0550(temp_a0, name);
        field->f0 = 0;
    }
    value = field->f4;
    if (value != 0) {
        func_01EF0550(heap, value);
        field->f0 = 0;
    }
}

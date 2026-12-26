/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct FormField FormField;
struct FormField {
    s32 name;
    s32 value;
};

s32 web_get_heap();
s32 heap_free(s32, s32);

/* Frees the name and value strings of a form field. */
void ui_form_field_free(FormField *field) {
    s32 temp_a0;
    s32 value;
    s32 heap;
    s32 name;

    heap = web_get_heap();
    name = field->name;
    temp_a0 = heap;
    if (name != 0) {
        heap_free(temp_a0, name);
        field->name = 0;
    }
    value = field->value;
    if (value != 0) {
        heap_free(heap, value);
        field->name = 0;
    }
}

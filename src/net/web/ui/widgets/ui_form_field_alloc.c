/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-gcse -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
} Type1;

extern s32 web_get_heap(void);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);
extern void assert_fail(s32 *, s32);
extern s32 ui_form_field_file_name[];

/* Allocates the 0x20-byte name and 0x101-byte value buffers of an empty form field. */
void ui_form_field_alloc(Type1 *field)
{
    s32 heap;

    if ((field->f0 != 0) || (field->f4 != 0)) {
        assert_fail(ui_form_field_file_name, 0x50);
    }
    heap = web_get_heap();
    field->f0 = func_01EF04A4(heap, 0x20, 0, 0x52, ui_form_field_file_name);
    field->f4 = func_01EF04A4(heap, 0x101, 0, 0x53, ui_form_field_file_name);
}

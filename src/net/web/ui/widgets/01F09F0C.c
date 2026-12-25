/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 ui_form_field_file_name[];
extern s32 web_get_heap(s32);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);

/* Allocates `size` bytes from the UI heap. */
s32 func_01F09F0C(s32 size)
{
    return func_01EF04A4(web_get_heap(size), size, 0, 0x6E, (s32)ui_form_field_file_name);
}

/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-gcse -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 {
    void *f0;
    void *f4;
} Type1;

void *libc_memset(void *, s32, s32);
void assert_fail(s32 *, s32);
extern s32 ui_form_field_file_name[];

/* Zeroes the name and value buffers of a form field. */
void ui_form_field_wipe(Type1 *field)
{
    if (field->f0 == NULL || field->f4 == NULL) {
        assert_fail(ui_form_field_file_name, 0x58);
    }
    libc_memset(field->f0, 0, 0x20);
    libc_memset(field->f4, 0, 0x101);
}

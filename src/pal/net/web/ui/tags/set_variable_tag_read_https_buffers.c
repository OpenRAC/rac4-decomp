/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern u8 str_httpsdecrypt_buffer[];
extern s32 ui_read_int_attribute(u8 *, u8 *, s32 *);
extern s32 D_0016A9C0;
extern u8 str_httpsencrypt_buffer[];
extern s32 D_0016A9C4;

/* Reads two optional integer attributes from the element into globals. */
void set_variable_tag_read_https_buffers(u8 **widget) {
    s32 first;
    s32 *destination = &D_0016A9C0;
    s32 second;

    first = -1;
    ui_read_int_attribute(*widget, str_httpsdecrypt_buffer, &first);
    second = -1;
    if (first != -1) *destination = first;
    ui_read_int_attribute(*widget, str_httpsencrypt_buffer, &second);
    if (second != -1) D_0016A9C4 = second;
}

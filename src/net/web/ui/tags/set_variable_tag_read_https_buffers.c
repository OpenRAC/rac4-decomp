/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_httpsdecrypt_buffer[];
extern s32 ui_read_int_attribute(u8 *, u8 *, s32 *);
extern s32 ssl_input_buffer_size;
extern u8 str_httpsencrypt_buffer[];
extern s32 ssl_output_buffer_size;

/* Reads two optional integer attributes from the element into globals. */
void set_variable_tag_read_https_buffers(u8 **widget) {
    s32 first;
    s32 *destination = &ssl_input_buffer_size;
    s32 second;

    first = -1;
    ui_read_int_attribute(*widget, str_httpsdecrypt_buffer, &first);
    second = -1;
    if (first != -1) *destination = first;
    ui_read_int_attribute(*widget, str_httpsencrypt_buffer, &second);
    if (second != -1) ssl_output_buffer_size = second;
}

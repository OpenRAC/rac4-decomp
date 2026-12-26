/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void ui_read_int_attribute(s32, void *, s32 *);
extern void rtcomm_sock_set_send_buffer_size(s32);
extern u8 str_rtcomm_sock_send_buffer[];
/* Reads an optional integer attribute from the element and stores it with `rtcomm_sock_set_send_buffer_size`. */
void set_variable_tag_read_send_buffer(s32 *widget) {
    s32 value = -1;
    ui_read_int_attribute(*widget, str_rtcomm_sock_send_buffer, &value);
    if (value != -1) {
        rtcomm_sock_set_send_buffer_size(value);
    }
}

/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

/* Stores a value in the global at 0x16E4C8. */
void rtcomm_sock_set_send_buffer_size(s32 value) {
    (*(s32 *)(0x16E4C8)) = value;
}

/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_assert_fail(void *, s32, void *);
extern s32 str_ssllib_c[];
extern s32 str_0_n_msg_size[];
extern s32 str_p_ssl_e_state_sslstate_server[];

/* Handles the server-hello-done message: expects it to be empty and advances the link state. */
s32 ssl_read_server_hello_done(s32 *state, s32 arg1, s32 length) {
    if (length != 0) {
        libc_assert_fail(str_ssllib_c, 0x405, str_0_n_msg_size);
    }
    if (*state != 8) {
        libc_assert_fail(str_ssllib_c, 0x408, str_p_ssl_e_state_sslstate_server);
    }
    *state = 9;
    return length;
}

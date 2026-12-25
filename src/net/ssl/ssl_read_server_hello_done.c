/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 libc_assert_fail(void *, s32, void *);
extern s32 D_00199F28[];
extern s32 D_0019A270[];
extern s32 D_0019A280[];

/* Handles the server-hello-done message: expects it to be empty and advances the link state. */
s32 ssl_read_server_hello_done(s32 *state, s32 arg1, s32 length) {
    if (length != 0) {
        libc_assert_fail(D_00199F28, 0x405, D_0019A270);
    }
    if (*state != 8) {
        libc_assert_fail(D_00199F28, 0x408, D_0019A280);
    }
    *state = 9;
    return length;
}

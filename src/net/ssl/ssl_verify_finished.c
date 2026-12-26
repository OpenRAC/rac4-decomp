/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 ssl_finished_hash(s32, s32, void *, s32);
extern void libc_assert_fail(void *, s32, void *);
extern s32 libc_memcmp(void *, void *, s32);
extern char str_ssllib_c[];
extern char str_n_msg_len_n_msg_size[];

/* Compares the server's finished message with the locally computed handshake digest; returns 0
   when they match. */
s32 ssl_verify_finished(void *link, u8 *record, u32 length)
{
    u8 expected[0x24];
    u8 r = ssl_finished_hash((s32)link, 0, expected, 0x24);
    if (r != length) {
        libc_assert_fail(str_ssllib_c, 0x423, str_n_msg_len_n_msg_size);
    }
    return libc_memcmp(record, expected, r | length);
}

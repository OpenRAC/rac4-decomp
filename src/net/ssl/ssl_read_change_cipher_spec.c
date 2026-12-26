/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SslLink SslLink;
struct SslLink {
    char _p0[0x4];
    s32 cipher_suite;
    s32 write_cipher_suite;
    s32 read_cipher_suite;
    char _p10[0x18];
    s32 read_sequence_low;
    s32 read_sequence_high;
};

s32 libc_assert_fail(void *, s32, void *);
s32 rt_rc4_init(void *, void *, s32);
s32 ssl_derive_keys(void *);
extern s32 str_ssllib_c[];
extern s32 ssl_assert_false_text[];
extern s32 str_n_msg_size_1[];
extern s32 ssl_assert_change_cipher_text[];

/* Handles the server's change-cipher-spec record: derives keys if needed and sets up the read
   cipher. */
s32 ssl_read_change_cipher_spec(SslLink *link, u8 *data, s32 length) {
    s32 temp_v1;

    if (length != 1) {
        libc_assert_fail(str_ssllib_c, 0x385, str_n_msg_size_1);
    }
    if (*data != 1) {
        libc_assert_fail(str_ssllib_c, 0x386, ssl_assert_change_cipher_text);
    }
    if ((link->write_cipher_suite == 0) && (link->read_cipher_suite == 0)) {
        ssl_derive_keys(link);
    }
    temp_v1 = link->cipher_suite;
    link->read_cipher_suite = temp_v1;
    if ((u32) (temp_v1 - 3) < 2U) {
        rt_rc4_init((void *)((u8 *)link + 0x312), (void *)((u8 *)link + 0x140), 0x10);
    } else {
        libc_assert_fail(str_ssllib_c, 0x3AB, ssl_assert_false_text);
    }
    link->read_sequence_low = 0;
    link->read_sequence_high = 0;
    return length;
}

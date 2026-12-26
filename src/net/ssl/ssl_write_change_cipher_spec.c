/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_assert_fail(char *file, s32 line, char *expr);
extern void rt_rc4_init(void *arg0, void *arg1, s32 arg2);
extern void ssl_derive_master_secret(void *arg0, void *arg1, void *arg2, void *arg3);
extern void ssl_derive_keys(void *arg0);
extern char str_client_msg_c[];
extern char ssl_client_assert_false_text[];

/* Writes the change-cipher-spec record, derives the master secret and keys if not yet done, sets
   up the write cipher and returns the record length (6). */
s32 ssl_write_change_cipher_spec(u8 *link, u8 *buffer) {
    s32 temp_v1;

    buffer[0] = 0x14;
    buffer[1] = 3;
    buffer[2] = 0;
    buffer[3] = 0;
    buffer[4] = 1;
    buffer[5] = 1;
    if (*(s32 *)(link + 8) == 0 && *(s32 *)(link + 0xC) == 0) {
        ssl_derive_master_secret(link + 0xE0, link + 0xB0, link + 0x70, link + 0x90);
        ssl_derive_keys(link);
    }
    temp_v1 = *(s32 *)(link + 4);
    *(s32 *)(link + 8) = temp_v1;
    if ((u32)(temp_v1 - 3) < 2) {
        rt_rc4_init(link + 0x210, link + 0x130, 0x10);
    } else {
        libc_assert_fail(str_client_msg_c, 0x1D0, ssl_client_assert_false_text);
    }
    *(s32 *)(link + 0x20) = 0;
    *(s32 *)(link + 0x24) = 0;
    return 6;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_assert_fail(char *file, s32 line, char *expr);
extern s32 rt_modular_power_reversed(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern char cert_source_file_path[];
extern char str_n_data_size_p_cert_pub[];

/* Encrypts a block of exactly the key length with the certificate's public key and returns that
   length, or 0 if the length differs. */
s32 cert_public_encrypt(u8 *certificate, s32 data, s32 length)
{
    s32 ret;

    ret = 0;
    if (length != *(s32 *)(certificate + 0x20)) {
        libc_assert_fail(cert_source_file_path, 0x611, str_n_data_size_p_cert_pub);
        ret = 0;
        if (length != *(s32 *)(certificate + 0x20)) {
            return ret;
        }
    }
    rt_modular_power_reversed((s32)certificate - *(s32 *)(certificate + 0x20) + 0x208, *(s32 *)(certificate + 0x20), *(s32 *)(certificate + 0x24), data, length);
    return length;
}

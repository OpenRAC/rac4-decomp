/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void md5_init(void *arg0);
extern s32 libc_strlen(u8 *arg0);
extern void md5_update(void *arg0, void *arg1, u64 arg2);
extern void md5_finish(void *arg0, void *arg1);
extern void digest_to_hex_string(void *arg0, void *arg1);
extern u8 str_http_2[];

/* Hashes a user string, part of `arg2`, an optional third string and a fixed suffix, and writes
   the digest as text to `out`. Probably part of HTTP digest authentication. */
void http_digest_hash_request(s32 arg0, u8 *first, s8 *second, u8 *third, void *out) {
    u8 context[0x80];
    u8 *temp_s0;
    s32 flag;

    md5_init(context);
    md5_update(context, first, (u32)libc_strlen(first));
    flag = *second;
    second = (s8 *)((u8 *)second + 8);
    if (flag != 0) {
        md5_update(context, second, (u32)(libc_strlen((u8 *)second) - 2));
    }
    if (third != NULL) {
        md5_update(context, third, (u32)libc_strlen(third));
    }
    temp_s0 = str_http_2;
    md5_update(context, temp_s0, (u32)libc_strlen(temp_s0));
    md5_finish(context, context + 0x70);
    digest_to_hex_string(context + 0x70, out);
}

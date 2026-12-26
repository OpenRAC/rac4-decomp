/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern void md5_init(void *arg0);
extern void md5_update(void *, s32, s32);
extern void md5_finish(void *, void *);
extern void digest_to_hex_string(void *, s32);
extern void assert_fail(const char *, s32);
extern s32 str_svbrowser_cpp[];

/* Writes the digest of 5000 bytes at `data` as text to `out`; asserts that `out_size` is 33, the
   output size. */
void web_manager_checksum_saved_state(s32 unused, s32 data, s32 out, s32 out_size) {
    u8 context[0x80];
    u8 *digest;

    if (out_size != 0x21) {
        assert_fail(str_svbrowser_cpp, 0x3CE);
    }
    libc_memset(context, 0, 0x70);
    digest = context + 0x70;
    libc_memset(digest, 0, 0x10);
    md5_init(context);
    md5_update(context, data, 0x1388);
    md5_finish(context, digest);
    digest_to_hex_string(digest, out);
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 ssl_finished_hash(s32, s32, void *, s32);
extern void libc_assert_fail(void *, s32, void *);
extern s32 func_0011A2DC(void *, void *, s32);
extern char D_00199F28[];
extern char D_0019A2B0[];

/* Compares the server's finished message with the locally computed handshake digest; returns 0
   when they match. */
s32 ssl_verify_finished(void *link, u8 *record, u32 length)
{
    u8 expected[0x24];
    u8 r = ssl_finished_hash((s32)link, 0, expected, 0x24);
    if (r != length) {
        libc_assert_fail(D_00199F28, 0x423, D_0019A2B0);
    }
    return func_0011A2DC(record, expected, r | length);
}

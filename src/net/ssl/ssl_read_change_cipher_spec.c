/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 f4;
    s32 f8;
    s32 fC;
    char _p10[0x18];
    s32 f28;
    s32 f2C;
};

s32 libc_assert_fail(void *, s32, void *);
s32 rt_rc4_init(void *, void *, s32);
s32 ssl_derive_keys(void *);
extern s32 D_00199F28[];
extern s32 D_0019A108[];
extern s32 D_0019A198[];
extern s32 D_0019A1A8[];

/* Handles the server's change-cipher-spec record: derives keys if needed and sets up the read
   cipher. */
s32 ssl_read_change_cipher_spec(Type1 *link, u8 *data, s32 length) {
    s32 temp_v1;

    if (length != 1) {
        libc_assert_fail(D_00199F28, 0x385, D_0019A198);
    }
    if (*data != 1) {
        libc_assert_fail(D_00199F28, 0x386, D_0019A1A8);
    }
    if ((link->f8 == 0) && (link->fC == 0)) {
        ssl_derive_keys(link);
    }
    temp_v1 = link->f4;
    link->fC = temp_v1;
    if ((u32) (temp_v1 - 3) < 2U) {
        rt_rc4_init((void *)((u8 *)link + 0x312), (void *)((u8 *)link + 0x140), 0x10);
    } else {
        libc_assert_fail(D_00199F28, 0x3AB, D_0019A108);
    }
    link->f28 = 0;
    link->f2C = 0;
    return length;
}

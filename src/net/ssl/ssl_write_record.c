/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Sess Sess;
struct Sess {
    char _p0[0x8];
    s32 f8;
    char _pC[0xC];
    s32 f18;
    char _p1C[0x1F4];
    char f210[0x214];
    u8 f424;
};

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_assert_fail(void *, s32, void *);
extern void rt_rc4_crypt(u8 *, u8 *, u32);
extern s32 ssl_record_mac(Sess *, s32, u8 *, u8, u8 *, u32);
extern s32 D_00199F28[];
extern s32 D_0019A108[];
extern s32 D_0019A380[];

/* Builds one record of the given type in the link's send buffer: header, data and MAC, then
   encrypts it. Returns the record's length. */
s32 ssl_write_record(Sess *link, u8 type, u8 *data, u32 length) {
    u8 *s2;
    u8 *s6;
    u8 *base;
    u32 s0;
    s32 s4;
    u32 code;
    u32 len;
    u32 written;

    s32 r;

    s2 = (u8 *)link + link->f18 + 0x424;
    code = link->f8;
    len = length;
    s6 = s2;
    switch (code) {
    case 3:
    case 4:
        s4 = 0x10;
        break;
    case 5:
        s4 = 0x14;
        break;
    default:
        s4 = 0x10;
        libc_assert_fail(D_00199F28, 0x53B, D_0019A108);
        break;
    }

    *s2 = type;
    s0 = len + s4;
    *++s2 = 3;
    *++s2 = 0;
    *++s2 = s0 >> 8;
    *++s2 = s0;
    s2++;
    s0 -= s4;
    libc_memcpy(s2, data, len);
    base = s2;
    s2 += s0;
    r = ssl_record_mac(link, 1, s2, *s6, base, s0);
    s2 += r;
    s0 += s4;
    written = s2 - base;
    s4 = s2 - s6;
    rt_rc4_crypt((u8 *)link + 0x210, base, s0);
    if (written != s0) {
        libc_assert_fail(D_00199F28, 0x562, D_0019A380);
    }
    link->f18 += s4;
    return s4;
}

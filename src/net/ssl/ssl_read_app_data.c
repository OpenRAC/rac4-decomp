/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x1C];
    s32 f1C;
    char _p20[0x3F8];
    s32 f418;
    char _p41C[0x4];
    s32 f420;
};

s32 libc_memcpy(s32, s32, u32);
s32 libc_assert_fail(void *, s32, void *);
extern s32 D_00199F28[];
extern s32 D_0019A310[];

/* Appends received application data to the link's output buffer and returns its length. */
u32 ssl_read_app_data(Type1 *link, s32 data, u32 length) {
    if ((u32) (link->f418 - link->f1C) < length) {
        libc_assert_fail(D_00199F28, 0x470, D_0019A310);
    }
    libc_memcpy(link->f420 + link->f1C, data, length);
    link->f1C = (s32) (link->f1C + length);
    return length;
}

/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type2 Type2;
struct Type2 {
    u32 f0;
    u32 f4;
    u8 *f8;
    s32 fC;
    s32 f10;
    s32 f14;
};
typedef struct Type3 Type3;
struct Type3 {
    u8 *f0;
    s32 f4;
    Type2 *f8;
};
extern void assert_fail(char *arg0, s32 arg1);
extern u8 D_0019E470[];

/* Hands out the free space of the buffer to receive into next through `span`. Returns 0 when
   neither buffer can take data. */
s32 net_download_get_buffer(u8 *download, s32 a1, Type3 *span) {
    Type2 *buffer;
    s32 found;
    Type2 *e0;
    Type2 *e1;
    Type2 *e2;
    Type2 *e3;
    u32 t;
    s32 used;
    s32 ge;

    buffer = NULL;
    found = 0;
    e0 = (Type2 *)(download + 0x8B90);
    if (e0->fC == 0 && (e1 = (Type2 *)(download + 0x8BA8), e1->fC == 0)) {
        t = e1->f4;
        if (e0->f4 == 0) {
            buffer = t == 0 ? e0 : e1;
        } else if (t == 0) {
            buffer = e0;
        } else {
            assert_fail((char *)D_0019E470, 0x356);
        }
    } else if (*(s32 *)(download + 0x8B9C) != 0 && (e2 = (Type2 *)(download + 0x8BA8), ge = e2->f4 >= e2->f0, ge == 0)) {
        buffer = e2;
    } else if (*(s32 *)(download + 0x8BB4) != 0) {
        e3 = (Type2 *)(download + 0x8B90);
        if (e3->f4 < e3->f0) {
            buffer = e3;
        }
    }
    if (buffer != NULL) {
        if (buffer->f8 == 0) {
            assert_fail((char *)D_0019E470, 0x368);
        }
        used = buffer->f4;
        found = 1;
        span->f8 = buffer;
        span->f4 = buffer->f0 - used;
        span->f0 = buffer->f8 + used;
        buffer->f10 = found;
        if (buffer->f4 == 0) {
            buffer->f14 = *(s32 *)(download + 0x8B8C);
        }
    }
    return found;
}

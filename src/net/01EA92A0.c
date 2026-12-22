/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 v; } __attribute__((packed)) PU32Us;
typedef struct { u8 b[0xB0]; } BodyUs;

extern s32 D_0021D9A0[];

s32 func_01EA92A0(s32 a0, s32 a1, s32 a2, u8 *arg3) {
    BodyUs buf;
    PU32Us hdr;
    void (*fn)(void *);
    s32 *tbl;

    hdr = *(PU32Us *)arg3;
    buf = *(BodyUs *)(arg3 + 4);

    tbl = D_0021D9A0;
    fn = (void (*)(void *))tbl[0];
    if (fn != 0) {
        *(s32 *)(buf.b + 0xA8) = (s32)(arg3 + 0xB4);
        *(s32 *)(buf.b + 0xAC) = tbl[1];
        fn(&buf);
    }
    return hdr.v;
}

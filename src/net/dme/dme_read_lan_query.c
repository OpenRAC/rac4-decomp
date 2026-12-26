/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s8 dme_version_format[];

typedef struct { s32 v[4]; } Blk16;
typedef struct { s32 v[18]; } Blk48;
typedef struct { s32 v[8]; } Blk32;

/* Unpacks the wire record of a LAN query chunk into the query structure and formats its version
   number as text. Returns 0. */
s32 dme_read_lan_query(void *query, void *wire) {
    s8 *dst;
    s8 *src;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;

    dst = query;
    src = wire;
    e = *(s32 *)(src + 0x0);
    f = *(s32 *)(src + 0x4);
    *(s32 *)(dst + 0x20) = e;
    *(s32 *)(dst + 0x1C) = f;
    if (*(s32 *)(src + 0x8) != 0) {
        *(s32 *)(dst + 0x8) = *(s32 *)(src + 0xC);
        libc_sprintf(dst + 0xC, dme_version_format, (u32)*(s32 *)(src + 0xC) >> 24, *(u8 *)(src + 0xE), (u32)*(s32 *)(src + 0xC) & 0xFFFF);
        a = *(s32 *)(src + 0x10);
        b = *(s32 *)(src + 0x1C);
        *(s32 *)(dst + 0x24) = a;
        *(s32 *)(dst + 0x38) = b;
        *(Blk16 *)(dst + 0x28) = *(Blk16 *)(src + 0x14);
        c = *(s32 *)(src + 0x20);
        d = *(s32 *)(src + 0x24);
        *(s32 *)(dst + 0x3C) = c;
        *(s32 *)(dst + 0x40) = d;
        *(Blk48 *)(dst + 0x44) = *(Blk48 *)(src + 0x28);
        *(Blk32 *)(dst + 0x8C) = *(Blk32 *)(src + 0x70);
        *(s32 *)(dst + 0x4) = *(s32 *)(src + 0x90);
    }
    return 0;
}

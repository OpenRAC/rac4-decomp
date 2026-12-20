/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004ED888 (src/levels/39_multiplayer_menu/L39_004ECE38.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern const unsigned long D_L39_004778B0[8][64];

extern void func_L39_004FA4E8(void *);

extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

extern s32 func_L39_004EA5A8(void *);

extern void *func_L39_004BEED8(s32);

extern void func_L39_004BEF28(void *);

extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* OpenSSL's RSA_verify_ASN1_OCTET_STRING */

extern s32 func_L39_004EA5A8(void *);

extern void func_L39_004FA4E8(void *);

extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

extern void *func_L39_004BEED8(s32);

extern void func_L39_004BEF28(void *);

/* OpenSSL 0.9.x SHA1_Update (sha_dgst.c, public source); ULONG is u64.
   The main block loop's pointer choice depends on the 2.9-ee cc1 reading past the end of
   reg_single_usage (loop.c combine_givs): on Windows the bytes after a HeapAlloc block are the next
   block's header, so it needs a wibo whose HeapAlloc leaves non-zero bytes there (stock wibo's
   mimalloc gives zeros, 20 words differ). Where that array ends depends on the function's pseudo
   count: `p[sw] = l; sw++;` (two fewer temporaries than `p[sw++] = l;`) puts it where retail's was. */
typedef struct {
    u64 h0, h1, h2, h3, h4;
    u64 Nl, Nh;
    u64 data[16];
    s32 num;
    void (*block)();
} S_004ED888;

#define c2nl_004ED888(c, l) (l = (((u64)(*((c)++))) << 24), \
                             l |= (((u64)(*((c)++))) << 16), \
                             l |= (((u64)(*((c)++))) << 8), \
                             l |= (((u64)(*((c)++)))))

void func_L00_00529688(S_004ED888 *c, u8 *data, u64 len) {
    u64 *p;
    s32 ew, ec, sw, sc;
    u64 l;

    if (len == 0)
        return;

    l = (c->Nl + (len << 3)) & 0xffffffff;
    if (l < c->Nl)
        c->Nh++;
    c->Nh += (len >> 29);
    c->Nl = l;

    if (c->num != 0) {
        p = c->data;
        sw = c->num >> 2;
        sc = c->num & 0x03;

        if ((c->num + len) >= 64) {
            l = p[sw];
            switch (sc) {
            case 0: l = ((u64)(*(data++))) << 24;
            case 1: l |= ((u64)(*(data++))) << 16;
            case 2: l |= ((u64)(*(data++))) << 8;
            case 3: l |= ((u64)(*(data++)));
            }
            p[sw] = l;
            sw++;
            for (; sw < 16; sw++) {
                c2nl_004ED888(data, l);
                p[sw] = l;
            }
            len -= (64 - c->num);

            c->block(c, p, 64);
            c->num = 0;
        } else {
            c->num += (s32)len;
            if ((sc + len) < 4) {
                l = p[sw];
                switch (sc) {
                case 0: l = ((u64)(*(data++))) << 24;
                    if (--len == 0) break;
                case 1: l |= ((u64)(*(data++))) << 16;
                    if (--len == 0) break;
                case 2: l |= ((u64)(*(data++))) << 8;
                }
                p[sw] = l;
            } else {
                ew = (c->num >> 2);
                ec = (c->num & 0x03);
                l = p[sw];
                switch (sc) {
                case 0: l = ((u64)(*(data++))) << 24;
                case 1: l |= ((u64)(*(data++))) << 16;
                case 2: l |= ((u64)(*(data++))) << 8;
                case 3: l |= ((u64)(*(data++)));
                }
                p[sw] = l;
                sw++;
                for (; sw < ew; sw++) {
                    c2nl_004ED888(data, l);
                    p[sw] = l;
                }
                if (ec) {
                    l = 0;
                    data += ec;
                    switch (ec) {
                    case 3: l = ((u64)(*(--data))) << 8;
                    case 2: l |= ((u64)(*(--data))) << 16;
                    case 1: l |= ((u64)(*(--data))) << 24;
                    }
                    p[sw] = l;
                }
            }
            return;
        }
    }

    p = c->data;
    while (len >= 64) {
        for (sw = 16 / 4; sw; sw--) {
            c2nl_004ED888(data, l); *(p++) = l;
            c2nl_004ED888(data, l); *(p++) = l;
            c2nl_004ED888(data, l); *(p++) = l;
            c2nl_004ED888(data, l); *(p++) = l;
        }
        p = c->data;
        c->block(c, p, 64);
        len -= 64;
    }
    ec = (s32)len;
    c->num = ec;
    ew = (ec >> 2);
    ec &= 0x03;

    for (sw = 0; sw < ew; sw++) {
        c2nl_004ED888(data, l);
        p[sw] = l;
    }
    l = 0;
    data += ec;
    switch (ec) {
    case 3: l = ((u64)(*(--data))) << 8;
    case 2: l |= ((u64)(*(--data))) << 16;
    case 1: l |= ((u64)(*(--data))) << 24;
    }
    p[sw] = l;
}

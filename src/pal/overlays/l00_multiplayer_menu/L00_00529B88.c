/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004ED888. */
#include "common.h"

typedef struct {
    u64 h0, h1, h2, h3, h4;
    u64 Nl, Nh;
    u64 data[16];
    s32 num;
    void (*block)();
} S;

#define c2nl(c, l) (l = (((u64)(*((c)++))) << 24), \
                             l |= (((u64)(*((c)++))) << 16), \
                             l |= (((u64)(*((c)++))) << 8), \
                             l |= (((u64)(*((c)++)))))

void func_L00_00529B88(S *c, u8 *data, u64 len) {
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
                c2nl(data, l);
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
                    c2nl(data, l);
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
            c2nl(data, l); *(p++) = l;
            c2nl(data, l); *(p++) = l;
            c2nl(data, l); *(p++) = l;
            c2nl(data, l); *(p++) = l;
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
        c2nl(data, l);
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

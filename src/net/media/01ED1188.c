/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Msg1188A;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Msg1188B;

typedef struct {
    u8 pad0[4];
    s32 (*f4)(s32, s32, s32, s32, s32, s32);
    u8 pad8[0x10];
    s32 (*f18)(s32, s32, s32, s32);
} Draw1188;

typedef struct {
    s32 f0;
    u8 pad4[0x4C];
    s32 f50;
    s32 f54;
    u8 pad58[8];
    s32 (*f60)(Msg1188A *);
    s32 f64;
    u8 pad68[8];
    void (*f70)(Msg1188B *);
    s32 f74;
    u8 pad78[0x14];
    u16 *f8C;
    u8 pad90[4];
    s32 f94;
    s32 f98;
    u8 pad9C[4];
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 *fB0;
} Conn1188;

extern Draw1188 *net_video_codec_api;

extern Conn1188 *net_media_get_session(void);
extern s32 media_fragment_ring_read(s32, s32, s32);

/* Dispatch positive-length messages with the index from the connection map. */
s32 func_01ED1188(void) {
    Conn1188 *c;
    s32 i;
    s32 j;
    s32 n;
    s32 idx;
    s32 len;

    idx = 0x100;
    c = net_media_get_session();
    if (c == 0) {
        return 0x1E;
    }
    for (i = 0; i < c->f0; i++) {
        if (c->fB0 == 0) {
            continue;
        }
        len = media_fragment_ring_read(c->fB0[i], c->f94, c->f98);
        n = c->f0;
        for (j = 0; j < n; j++) {
            if (c->f8C[j] == i) {
                idx = j;
                break;
            }
        }
        if (len <= 0) {
            continue;
        }
        if (c->f60 != 0) {
            Msg1188A m;

            net_video_codec_api->f4(c->f50, c->f54, c->fA0, c->fA4, c->fA8, c->f94);
            net_video_codec_api->f18(c->fA0, c->fA4, c->fA8, c->fAC);
            {
                s32 data = c->fAC;
                s32 user = c->f64;
                m.f4 = data;
                m.fC = user;
            }
            m.f0 = idx;
            m.f8 = 0;
            c->f60(&m);
        } else if (c->f70 != 0) {
            Msg1188B m;
            s32 data = c->f94;
            s32 user = c->f74;

            m.f4 = data;
            m.f8 = len;
            m.f10 = user;
            m.f0 = idx;
            m.fC = 0;
            c->f70(&m);
        }
    }
    return 0;
}

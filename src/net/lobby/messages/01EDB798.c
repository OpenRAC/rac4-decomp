/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    u8 *f0;
    u8 *f4;
    u8 *f8;
    s32 fC;
    s32 f10;
};

typedef struct Type3 Type3;
struct Type3 {
    Type1 f0;
    s32 f14;
    s32 f18;
    u8 *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
};

typedef struct Type2 Type2;
struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

extern s32 func_01EDB5C0(s32 ctx, u8 *buf, u8 *o);
extern s32 func_01EAA130(s32 mode, Type1 *c, u8 *buf, u32 n);
extern void *func_0011A41C(u8 *dst, u8 *src, s32 n);
extern s32 net_send_message(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Encodes the 20-byte header of rpc with func_01EDB5C0, writes the total length at +0x2C, places the header before any pending data and sends it with `net_send_message`. */
s32 func_01EDB798(Type3 *rpc, Type2 *dest) {
    Type1 header_stream;
    s32 header_len;
    s32 data_len;
    u8 *p;
    s32 ret;

    if (rpc == NULL) {
        return -0x15;
    }
    if (dest == NULL) {
        return -0x15;
    }
    header_stream = rpc->f0;
    header_stream.f8 = header_stream.f0;
    ret = func_01EDB5C0(1, (u8 *)&header_stream, (u8 *)rpc);
    if (ret != 0) {
        return ret;
    }
    data_len = rpc->f0.f8 - rpc->f1C;
    header_len = header_stream.f8 - header_stream.f0;
    header_stream.f8 = header_stream.f0;
    rpc->f2C = data_len + header_len + (rpc->f0.fC > 0);
    if (func_01EAA130(1, &header_stream, (u8 *)&rpc->f2C, 4) == 0) {
        return -0xA;
    }
    if (data_len != 0) {
        p = rpc->f1C - header_len;
        func_0011A41C(p, header_stream.f0, header_len);
    } else {
        p = rpc->f0.f0;
    }
    if (net_send_message(dest->f8, dest->fC, rpc->f2C, (s32)p) != 0) {
        return -5;
    }
    return 0;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef enum { ERR_NONE, ERR_LAST = 0xFFFF } Err;
typedef enum { STATE_IDLE, STATE_BUSY } State;
typedef struct { s32 f0; s32 f4; } A8;
typedef struct { u8 b[4]; } Buf4;
typedef struct { s32 f0; u16 f4; } AddressQueryReply;
typedef union { u16 h; u8 b[8]; } Port;

typedef struct Obj Obj;
struct Obj {
    s32 f0;
    char _p4[8];
    A8 fC;
    char _p14[4];
    s32 f18;
    A8 f1C;
    s32 f24;
    Err f28;
    s32 f2C[2];
    u32 f34;
    s32 f38;
    State f3C;
    void (*f40)(Obj *, s32, A8, s32);
};
extern s32 rt_socket_send_to(s32, A8, s32, Buf4 *, s32, s32 *);
extern s32 rt_socket_receive_from(s32, A8 *, s32 *, AddressQueryReply *, s32, u32 *);
extern s32 net_clock_read(s32 *);
extern s32 net_clock_elapsed_ms(s32 *, u32 *);

/* Stores a port in the other byte order. */
static inline void swap_into(u16 *p, u16 v) {
    *p = (v >> 8) | (v << 8);
}

/* Ends the query with an error code and tells the callback. */
static inline void finish(Obj *o, Err err) {
    o->f28 = err;
    o->f3C = 0;
    o->f40(o, o->f28, o->fC, o->f18);
}

/* Polls a pending address query: takes the reply when it comes from the server that was asked, otherwise asks again
   every 800 ticks, five times at most, and hands the outcome to the callback. */
s32 net_address_query_poll_reply(Obj *o) {
    AddressQueryReply reply;
    A8 from;
    Port port;
    Buf4 buf;
    s32 fromPort;
    u32 count = 0;
    u32 elapsed;
    s32 sent;
    s32 err;
    s32 to;
    s32 result = 0;

    port.h = 0;
    err = rt_socket_receive_from(o->f0, &from, &fromPort, &reply, 6, &count);
    if (err == 0 && count == 6) {
        if (o->f1C.f0 == from.f0 && fromPort == o->f24) {
            o->fC.f0 = reply.f0;
            swap_into(&port.h, reply.f4);
            o->f18 = port.h;
            o->f38 = 1;
            o->f28 = 0;
            net_clock_read(o->f2C);
            o->f3C = 0;
            o->f40(o, o->f28, o->fC, o->f18);
        } else {
            result = 0xD6DF;
        }
    }
    if (o->f3C != 0) {
        net_clock_elapsed_ms(o->f2C, &elapsed);
        if (elapsed > 800) {
            if (o->f34 < 5) {
                to = o->f24;
                sent = 0;
                buf.b[2] = 0xE4;
                err = rt_socket_send_to(o->f0, o->f1C, to, &buf, 4, &sent);
                if (err == 0 && sent == 4) {
                    net_clock_read(o->f2C);
                    o->f34++;
                } else {
                    finish(o, err);
                }
            } else {
                finish(o, 0xD6D9);
            }
        }
    }
    return result;
}

/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"

typedef struct {
    u16 f0;
    u16 f2;
} Hdr;

typedef struct {
    void *p;
    u32 len;
} Vec;

typedef struct {
    Vec v[8];
    s32 total;
    s32 count;
} Msg;

typedef struct PalNetTransportPeer {
    s32 f0;
    char _p4[0x10];
    u8 f14[0x60 - 0x14];
    s32 f60;
    u16 f64;
    char _p66[0x7C - 0x66];
    s32 f7C;
    s32 f80;
    char _p84[4];
    s32 f88;
} Peer;

extern void net_packet_write_header(void *, Peer *, u16, s32, Hdr *);
extern s32 net_queue_packet(void *, void *, Msg *, s32, s32);

// Clears four words of arg1; from state 0xD (to 6) or 4 (to 5) builds a header with `net_packet_write_header`,
// sends it as a one-entry list through `net_queue_packet` and decrements the halfword at +0x64 when that
// returns non-zero; any other non-zero state goes to 5.
void func_01EBE4D8(void *arg0, Peer *arg1) {
    Hdr hdr;
    Msg msg;
    Hdr info;
    s32 state;

    if (arg0 == 0 || arg1 == 0) {
        return;
    }
    state = arg1->f0;
    arg1->f7C = 0;
    arg1->f80 = 0;
    arg1->f88 = 0;
    arg1->f60 = 0;
    if (state == 0xD || state == 4) {
        if (state != 0xD) {
            arg1->f0 = 5;
        } else {
            arg1->f0 = 6;
        }
        net_packet_write_header(arg0, arg1, 0x4000, 0, &hdr);
        ((u8 *)&info)[0] = ((u8 *)&hdr)[0];
        ((u8 *)&info)[1] = ((u8 *)&hdr)[1];
        info.f0 &= 0xF800;
        if (info.f0 & 0x6000) {
            info.f2 = 4;
        } else {
            info.f2 = 2;
        }
        msg.count = 0;
        msg.total = 0;
        msg.v[msg.count].p = &hdr;
        msg.v[msg.count].len = info.f2;
        msg.total += info.f2;
        msg.count++;
        if (net_queue_packet(arg0, arg1->f14, &msg, 0x2000, 0) != 0) {
            arg1->f64--;
        }
    } else if (state != 0) {
        arg1->f0 = 5;
    }
}

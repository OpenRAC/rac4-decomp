/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/net_peers.h"
#include "net_configured_address.h"

typedef struct {
    s32 status;
    PalNetTransportPeer *first, *second;
    u8 pad0C[0x18];
    u16 token;
    u8 pad26[0xE];
    u16 order;
    u8 pad36[0x16];
    s32 local;
} Slot;

typedef struct {
    void *transport;
    u8 pad04[0x180];
    Slot *peers;
    u8 pad188[0x14];
    u16 count;
    u8 pad19E[4];
    u16 target, selected;
    u8 pad1A6[0x2A];
    u32 option1, option2;
    u8 pad1D8[8];
    u16 maxOrder;
    u8 pad1E2[2];
    s32 flag;
} Conn;

typedef struct {
    u8 pad00[4];
    NetAddressWords first __attribute__((packed));
    NetAddressWords second __attribute__((packed));
    u16 firstId, secondId;
    u16 index, target, order, token, last;
    u8 flag, pad23;
} Packet;

typedef struct {
    NetAddressWords address;
    s32 id, index;
    u16 key;
    u32 option1, option2;
    void (*onFirst)(void *, void *, u32, s32, void **);
    void (*onSecond)(s32, s32, u8 *, s32, s32, s32, s32 *);
    Conn *owner;
} Request;

extern void func_01EB9880__pal(void *, s32 *, u16 *);
extern void func_01EBD390(void *, void *);
extern void func_01EBE608(s32 *, s32);
extern void func_01EB8EF8(void *, void *, u32, s32, void **);
extern void func_01EB9000(s32, s32, u8 *, s32, s32, s32, s32 *);
extern s32 func_01EBB980(Conn *, Request *, PalNetTransportPeer **);
extern s32 func_01EBF0A0(s32, s32 *);
extern s32 func_01EBE248(void *, void *, void **);
extern s32 func_01EBF148(void *, Request *, PalNetTransportPeer **);

/* Update the selected peer slot and try each of its two addresses. */
s32 func_01EB9D10__pal(Conn *c, u16 src, u8 *pkt)
{
    Request req;
    Packet data;
    u16 index = 0xFFFE;
    s32 status = 0;
    s32 result = 6;
    Slot *slot;
    s32 local;
    PalNetTransportPeer **peer;
    s32 i;
    s32 error;

    data = *(Packet *)pkt;
    req.index = data.index;
    if (data.index >= c->count)
        return 0xD4EC;
    slot = &c->peers[data.index];
    slot->order = data.order;
    if (c->maxOrder < data.order)
        c->maxOrder = data.order;
    func_01EB9880__pal(c, &status, &index);
    if (status == 0 || status == 7 || status == 8) {
        if (c->target != data.target) {
            local = slot->local;
            *slot = c->peers[0];
            slot->local = local;
            func_01EBD390(c, c->peers);
            c->target = data.target;
            if (slot->first)
                func_01EBE608((s32 *)slot->first, data.target);
            if (slot->second)
                func_01EBE608((s32 *)slot->second, data.target);
        }
        if (data.order == data.last) {
            if (status == 0) {
                c->selected = req.index;
                slot->status = 7;
                c->flag = data.flag;
                return 0;
            }
            return 0;
        }
        if (data.index == data.target) {
            slot->order = data.order;
            return 0;
        }
        req.option1 = c->option1;
        req.option2 = c->option2;
        req.onSecond = func_01EB9000;
        req.onFirst = func_01EB8EF8;
        req.key = data.token;
        req.address = data.first;
        req.id = data.firstId;
        req.owner = c;
        i = 2;
        peer = &slot->first;
        do {
            if (!func_01EA8BA0(req.address) && req.id) {
                error = func_01EBB980(c, &req, peer);
                if (error)
                    return error;
                if (*peer) {
                    func_01EBE608((s32 *)*peer, data.index);
                    result = func_01EBF0A0((s32)c->transport, (s32 *)*peer);
                } else if (data.order < data.last) {
                    result = func_01EBE248(c->transport, &req, (void **)peer);
                } else if (data.order > data.last) {
                    result = func_01EBF148(c->transport, &req, peer);
                }
                if (result)
                    return result;
                slot->status = 2;
                slot->token = data.token;
            }
            req.address = data.second;
            peer = &slot->second;
            req.id = data.secondId;
        } while (--i);
    }
    return 0;
}

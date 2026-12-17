/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 id;
    s32 mode;
    s32 type;
    u8 padC[0x34];
    u8 caps0;
    u8 caps1;
    u8 pad42[0x22];
    s32 port;
    u32 key;
    u8 hasPort;
    u8 caps;
    u8 pad6E[0xA];
    s32 remotePort;
    u8 pad7C[4];
    u8 addr[8];
    s32 port2;
    u8 pad8C[0x10];
    void *dst;
    void *ctx;
    void (*onConnect)(void *, s32, s32, u32, s32);
} Peer_1EC5A10;

typedef struct {
    u8 pad0[8];
    s32 id;
    s32 state;
    u8 pad10[0x2C];
    s32 pending;
} Session_1EC5A10;

typedef struct {
    u8 pad0[0x24];
    s32 (*recvRaw)(s32, s32, u8 *);
    u8 pad28[0x18];
    s32 (*recv)(s32, u32, u32, u8 *, s32);
    u8 pad44[0x14];
    void (*connected)(s32, s32);
} NetHooks_1EC5A10;

typedef s32 (*Handler_1EC5A10)(Peer_1EC5A10 *, s32, u8 *, u32);

extern s32 D_0016955C;
extern NetHooks_1EC5A10 *D_001681A0;

extern void func_01EA98C0(u8 *, u32 *);
extern void func_01EA9850(u8 *, void *);
extern void func_01EABEE0(void);
extern s32 func_01EC5618(void *, s32, s32, void *, u32, s32);
extern void func_01EA8C68(void *, u8 *);
extern s32 func_01EC51F8(s32);
extern s32 func_01EC6770(Session_1EC5A10 *, s32, u8 *, s32);
extern s32 func_01EC6498(Session_1EC5A10 *, s32, u8 *, s32);
s32 func_01EC5D90(Peer_1EC5A10 *, s32, u8 *, u32);
s32 func_01EC6008(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC6150(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC61F0(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC63C0(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC64C8(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC6588(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC6650(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC6728(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC6F00(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC7DC0(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC7E20(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC8290(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC85B8(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC8930(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC8AA8(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC8BA8(Peer_1EC5A10 *, s32, u8 *, u32);

s32 func_01EC5A10(Peer_1EC5A10 *peer, Session_1EC5A10 *s, s32 hdr, u8 *data, s32 len) {
    s32 has = (hdr >> 7) & 1;
    u32 tag;
    u32 port;
    s32 ret;
    s32 r;
    Handler_1EC5A10 h;

    hdr &= 0x7F;
    tag = 0;
    ret = 0;
    if (peer->id != s->id) {
        return 2;
    }
    if (has && len != 0) {
        func_01EA98C0(data, &tag);
        data += 4;
        if (s->state != 1) {
            return 0xCB30;
        }
        if (tag == 0) {
            return 0xCB31;
        }
        if (hdr == 3 || hdr == 0x33 || hdr == 0x1B) {
            port = 0;
            func_01EA9850(data, &port);
            port = 0xFFFF;
            if (D_0016955C == 0 && peer->mode == 1 && (hdr == 3 || hdr == 0x33)) {
                r = 0;
            } else {
                r = D_001681A0->recv(peer->id & 0x7FFFFFFF, port, tag, data + 2, len - 2);
            }
        } else {
            if (D_0016955C == 0 && peer->mode == 1 &&
                (hdr == 2 || hdr == 4 || hdr == 0x32 || hdr == 0x34)) {
                r = 0;
            } else {
                r = D_001681A0->recv(peer->id & 0x7FFFFFFF, 0xFFFF, tag, data, len);
            }
        }
        if (r != 0) {
            return 0xC544;
        }
    }
    h = 0;
    switch (hdr) {
        case 26:
            h = func_01EC6150;
            break;
        case 5:
            s->pending--;
            break;
        case 6:
        case 7:
            h = func_01EC5D90;
            break;
        case 8:
        case 9:
            h = func_01EC61F0;
            break;
        case 17:
            h = func_01EC64C8;
            break;
        case 20:
            D_001681A0->recvRaw(peer->id & 0x7FFFFFFF, peer->id, data);
            break;
        case 24:
            h = func_01EC6650;
            break;
        case 25:
            if (peer->type == 6) {
                h = func_01EC6008;
            }
            break;
        case 19:
        case 27:
            h = func_01EC6588;
            break;
        case 28:
            h = func_01EC6728;
            break;
        case 29:
            ret = func_01EC6770(s, hdr, data, len);
            break;
        case 30:
            h = func_01EC6F00;
            break;
        case 31:
            ret = func_01EC6498(s, hdr, data, len);
            break;
        case 34:
            h = func_01EC8290;
            break;
        case 37:
            h = func_01EC8930;
            break;
        case 38:
            h = func_01EC7E20;
            break;
        case 40:
            h = func_01EC8AA8;
            break;
        case 42:
            h = func_01EC8BA8;
            break;
        case 44:
            break;
        case 46:
            h = func_01EC7DC0;
            break;
        case 48:
            h = func_01EC85B8;
            break;
        default:
            ret = 4;
            break;
        case 2:
        case 3:
        case 4:
        case 10:
        case 50:
        case 51:
        case 52:
            if (peer->type == 8) {
                h = func_01EC63C0;
            }
            break;
    }
    if (h != 0) {
        ret = h(peer, hdr, data, len);
    }
    return ret;
}

s32 func_01EC5D90(Peer_1EC5A10 *peer, s32 type, u8 *data, u32 len) {
    u16 remote;
    u16 port;
    u8 msg[2];
    u32 key;
    u32 off;
    s32 mode;
    s32 r;
    s32 id;

    mode = 0;
    if (type == 7) {
        off = 0;
        if (!(off + 1 < len)) {
            return 0xCB20;
        }
        func_01EA9850(data, &port);
        data += 2;
        msg[0] = peer->caps0;
        msg[1] = peer->caps1;
        peer->hasPort = peer->caps0;
        peer->port = port;
        peer->caps = peer->caps1;
        if (peer->caps1 & 4) {
            func_01EABEE0();
        }
        r = func_01EC5618(peer->dst, 0x21, 0xFFFF, msg, 2, 0xC0);
        if (r != 0) {
            return r;
        }
        off += 2;
        if (!(off + 1 < len)) {
            return 0xCB20;
        }
        func_01EA98C0(data, &key);
        data += 4;
        peer->key = key;
        off += 4;
    } else if (type == 6) {
        if (len == 0) {
            return 0xCB20;
        }
        off = 1;
        switch (*data++) {
            case 0:
                mode = 2;
                break;
            case 1:
                mode = 4;
                break;
            case 2:
                mode = 5;
                break;
            case 3:
                mode = 6;
                break;
            case 4:
                mode = 7;
                break;
            case 5:
                mode = 8;
                break;
            case 6:
                mode = 9;
                break;
            default:
                return 0xCB20;
        }
    } else {
        return 0xCB20;
    }
    if (!(off + 1 < len)) {
        return 0xCB20;
    }
    func_01EA9850(data, &remote);
    data += 2;
    off += 2;
    if (len < off + 0x10) {
        return 0xCB20;
    }
    func_01EA8C68(peer->addr, data);
    if (type == 7) {
        peer->remotePort = remote;
        if (peer->hasPort == 0) {
            peer->port = 0;
            peer->remotePort = 1;
        }
        if (D_001681A0 != 0) {
            D_001681A0->connected(peer->id & 0x7FFFFFFF, peer->port);
        }
        if (peer->mode == 0) {
            peer->type = type;
        } else if (peer->mode == 1) {
            peer->type = 5;
        } else {
            return 4;
        }
        return 0;
    }
    peer->type = 0xB;
    if (peer->onConnect != 0) {
        id = peer->id;
        peer->onConnect(peer->ctx, 0, 0, remote, mode);
        if (func_01EC51F8(id) == 0) {
            return 0xCB23;
        }
    }
    return 0xCB24;
}

s32 func_01EC6008(Peer_1EC5A10 *peer, s32 type, u8 *data, u32 len) {
    u32 v;
    u32 key;
    u32 off;
    s32 r;

    if (peer->type != 6) {
        return 0xCB20;
    }
    if (peer->mode != 1) {
        return 0xCB20;
    }
    if (len == 0) {
        return 0xCB20;
    }
    off = 0;
    if (!(off + 1 < len)) {
        return 0xCB20;
    }
    func_01EA9850(data, &v);
    data += 2;
    off += 2;
    if ((u16)v != peer->port) {
        return 0xCB20;
    }
    if (!(off + 1 < len)) {
        return 0xCB20;
    }
    func_01EA98C0(data, &key);
    data += 4;
    off += 4;
    if (key != peer->key) {
        return 0xCB20;
    }
    if (!(off + 1 < len)) {
        return 0xCB20;
    }
    func_01EA9850(data, &v);
    data += 2;
    off += 2;
    if (len < off + 0x10) {
        return 0xCB20;
    }
    func_01EA8C68(peer->addr, data);
    data += 0x10;
    off += 0x10;
    if (!(off + 1 < len)) {
        return 0xCB20;
    }
    func_01EA9850(data, &v);
    peer->port2 = (u16)v;
    r = func_01EC5618(peer->dst, 0x17, 0xFFFF, 0, 0, 0xC0);
    if (r != 0) {
        return r;
    }
    peer->type = 7;
    return 0;
}

/* cflags: @ee296 -O2 -G0 */
/* Network poll: runs the per-peer state machine, notifies peers, frees a dead peer and delivers queued datagrams. */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 b0; u8 b1; } U2;
typedef struct { u8 b[8]; } A8;
typedef struct { s32 f0; s32 f4; } Type2;
typedef struct { u16 f0; u16 f2; u16 f4; } Buf6;
typedef struct { A8 a; s32 port; } Addr;

typedef struct Node {
    s32 f0;
    struct Node *f4;
    u8 data[1];
} Node;

typedef struct {
    u8 _p0[0xC];
    void *head;
} Queue;

struct Net;

typedef struct Peer {
    s32 f0;
    s32 f4;
    Type2 f8;
    s32 f10;
    s32 f14[4];
    Queue f24;
    s32 f34[2];
    s32 f3C[2];
    u32 f44;
    u8 _p48[0x5E - 0x48];
    u16 f5E;
    u8 _p60[0x68 - 0x60];
    u16 f68;
    u8 _p6A[0x70 - 0x6A];
    s32 f70;
    s32 f74;
    u8 _p78[0x7C - 0x78];
    void (*f7C)(struct Net *, struct Peer *, u8 *, u16, s32, u32, s32);
    void (*f80)(struct Net *, struct Peer *, s32, s32, s32);
    s32 f84;
    s32 f88;
    struct Peer *f8C;
} Peer;

typedef struct Net {
    u8 *f0;
    u8 _p4[0xC - 0x4];
    Peer *fC;
    void *f10;
    u8 _p14[0x2C - 0x14];
    Queue f2C;
    u8 _p3C[0x44 - 0x3C];
    s32 f44;
    u8 _p48[0x4C - 0x48];
    s32 f4C[2];
    s32 f54;
    u8 _p58[0x70 - 0x58];
    u32 f70;
    u8 _p74[0x84 - 0x74];
    s32 f84;
    u8 _p88[0xA0 - 0x88];
    void (*fA0)(struct Net *, A8, s32, u8 *, u16, s32);
    u8 _pA4[0xAC - 0xA4];
    s32 fAC;
} Net;

typedef struct Type1 {
    u8 pad0[0x50];
    void (*f50)(s32, s32);
} Type1;

extern Type1 *net_callbacks;
extern void *memcpy(void *, const void *, unsigned int);
extern s32 libc_memset(void *, s32, s32);
extern s32 func_01EC28B8(void *);
extern s32 net_clock_elapsed_ms(void *, u32 *);
extern s32 func_01EC0490(Net *);
extern s32 net_clock_get(void *);
extern s32 func_01EA7538(void);
extern s32 net_endpoint_receive(Net *);
extern s32 func_01EBFED0(Net *, Peer *);
extern void net_queue_free_all(s32 *);
extern void net_queue_destroy(Queue *);
extern s32 dme_heap_free(s32 *);
extern s32 rt_socket_send_to(u8 *, Type2, s32, s32, s32, s32 *);
extern s32 net_clock_read(void *);
extern u16 net_packet_get_sequence(u8 *);
extern s32 func_01EB6428(Queue *, void *);
extern void net_endpoint_remove_connection(Net *, Peer *);

static inline void hdr_read(u8 *d, u16 *flags, u16 *hl, u16 *len) {
    ((U2 *)flags)->b0 = ((U2 *)d)->b0;
    ((U2 *)flags)->b1 = ((U2 *)d)->b1;
    *flags &= 0xF800;
    if (*flags & 0x6000) {
        *hl = 4;
    } else {
        *hl = 2;
    }
    ((U2 *)len)->b0 = ((U2 *)d)->b0;
    ((U2 *)len)->b1 = ((U2 *)d)->b1;
    *len &= 0x7FF;
}

s32 net_endpoint_update(Net *endpoint) {
    Buf6 buf;
    u16 flags1;
    u16 hl1;
    u16 len1;
    u16 flags2;
    u16 hl2;
    u16 len2;
    u32 elapsed_ms;
    s32 cnt;
    u32 tag;
    Peer *connection;
    Peer *dead_connection;
    Node *queued;
    Node *finished;
    u8 *payload;
    u8 *d;
    Addr *ad;
    s32 notify;
    s32 event_code;
    s32 ok;
    s32 result;

    event_code = -1;
    dead_connection = 0;
    len1 = 0;
    tag = 0;
    cnt = 0;
    if (endpoint == 0) {
        return 0xD2F2;
    }
    if (endpoint->f10 != 0) {
        func_01EC28B8(endpoint->f10);
    }
    if (endpoint->f84 != 0) {
        return 0;
    }
    if (endpoint->f44 != 0) {
        net_clock_elapsed_ms(endpoint->f4C, &elapsed_ms);
        if (elapsed_ms >= endpoint->f70 || endpoint->f54 != 0) {
            result = func_01EC0490(endpoint);
            if (result != 0) {
                return result;
            }
            net_clock_get(endpoint->f4C);
            endpoint->f54 = 0;
        }
    }
    func_01EA7538();
    result = net_endpoint_receive(endpoint);
    if (result != 0) {
        return result;
    }
    connection = endpoint->fC;
    while (connection != 0) {
        if (connection->f0 != 0) {
            result = func_01EBFED0(endpoint, connection);
            if (result != 0) {
                return result;
            }
        }
        notify = 0;
        switch (connection->f0) {
        case 0:
        case 1:
        case 11:
            break;
        case 2:
            notify = 1;
            event_code = 3;
            break;
        case 3:
            net_queue_free_all(connection->f14);
            notify = 1;
            event_code = 2;
            break;
        case 4:
            notify = 1;
            event_code = 4;
            break;
        case 5:
            net_clock_elapsed_ms(connection->f34, &elapsed_ms);
            if (elapsed_ms != 0) {
                net_queue_destroy((Queue *)connection->f14);
                net_queue_destroy(&connection->f24);
                dme_heap_free(&connection->f84);
                if (net_callbacks != 0) {
                    net_callbacks->f50(-1, connection->f74);
                }
                dead_connection = connection;
            }
            break;
        case 6:
            net_clock_elapsed_ms(connection->f34, &elapsed_ms);
            if (elapsed_ms > 2000) {
                connection->f0 = 5;
            }
            break;
        case 7:
            connection->f0 = 5;
            notify = 1;
            event_code = 5;
            break;
        case 8:
            notify = 1;
            event_code = 0;
            break;
        case 9:
        case 10:
            net_clock_elapsed_ms(connection->f34, &elapsed_ms);
            if (elapsed_ms > 30000) {
                connection->f0 = 3;
            }
            break;
        case 12:
            connection->f0 = 0xD;
            notify = 1;
            event_code = 1;
            break;
        case 13:
            net_clock_elapsed_ms(connection->f3C, &elapsed_ms);
            if (elapsed_ms > 2000) {
                libc_memset(&buf, 0, 6);
                buf.f0 |= connection->f5E & 0x3FF;
                rt_socket_send_to(endpoint->f0, connection->f8, connection->f10, (s32)&buf, 6, &cnt);
                net_clock_read(connection->f3C);
            }
            net_clock_elapsed_ms(connection->f34, &elapsed_ms);
            if (connection->f44 < elapsed_ms) {
                connection->f0 = 3;
                break;
            }
            queued = &connection->f24 ? connection->f24.head : 0;
            while (queued != 0) {
                finished = 0;
                if (queued->f0 != 0) {
                    len1 = 0;
                    d = queued ? queued->data : 0;
                    ok = 0;
                    if (*(u16 *)d & 0x4000) {
                        if (net_packet_get_sequence(d) == connection->f68 + 1) {
                            ok = 1;
                            connection->f68 = net_packet_get_sequence(d);
                            if (connection->f68 == 0xFFFF) {
                                connection->f68 = 0;
                            }
                        }
                    } else {
                        ok = 1;
                    }
                    if (ok) {
                        hdr_read(d, &flags1, &hl1, &len1);
                        payload = d + hl1;
                        memcpy(&tag, payload + len1, 4);
                        if (connection->f7C != 0) {
                            connection->f7C(endpoint, connection, payload, len1, connection->f70, tag, connection->f88);
                        }
                        finished = queued;
                    }
                }
                queued = queued->f4;
                if (finished != 0) {
                    func_01EB6428(&connection->f24, finished);
                }
            }
            break;
        }
        if (notify) {
            if (connection->f80 != 0) {
                connection->f80(endpoint, connection, event_code, connection->f4, connection->f88);
            } else {
                connection->f0 = 5;
            }
        }
        connection = connection->f8C;
        if (dead_connection != 0) {
            net_endpoint_remove_connection(endpoint, dead_connection);
            libc_memset(dead_connection, 0, 0x90);
        }
    }
    queued = &endpoint->f2C ? endpoint->f2C.head : 0;
    while (queued != 0) {
        finished = 0;
        if (queued != 0 && queued->f0 != 0) {
            d = queued->data + sizeof(Addr);
            len2 = 0;
            ad = (Addr *)queued->data;
            hdr_read(d, &flags2, &hl2, &len2);
            finished = queued;
            endpoint->fA0(endpoint, ad->a, ad->port, d + hl2, len2, endpoint->fAC);
        }
        queued = queued ? queued->f4 : 0;
        if (finished != 0) {
            func_01EB6428(&endpoint->f2C, finished);
        }
    }
    return 0;
}

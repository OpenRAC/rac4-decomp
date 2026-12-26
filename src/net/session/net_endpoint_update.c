/* cflags: @ee296 -O2 -G0 */
/* Network poll: runs the per-peer state machine, notifies peers, frees a dead peer and delivers queued datagrams. */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 low; u8 high; } HeaderBytePair;
typedef struct { u8 b[8]; } A8;
typedef struct { s32 f0; s32 f4; } Type2;
typedef struct { u16 f0; u16 f2; u16 f4; } KeepAlivePacket;
typedef struct { A8 a; s32 port; } Addr;

typedef struct Node {
    s32 f0;
    struct Node *next;
    u8 data[1];
} Node;

typedef struct {
    u8 _p0[0xC];
    void *head;
} Queue;

struct Net;

typedef struct Peer {
    s32 state;
    s32 f4;
    Type2 address;
    s32 port;
    s32 f14[4];
    Queue receive_queue;
    s32 f34[2];
    s32 last_keepalive_time[2];
    u32 timeout_ms;
    u8 _p48[0x5E - 0x48];
    u16 id;
    u8 _p60[0x68 - 0x60];
    u16 delivered_sequence;
    u8 _p6A[0x70 - 0x6A];
    s32 f70;
    s32 f74;
    u8 _p78[0x7C - 0x78];
    void (*receive_handler)(struct Net *, struct Peer *, u8 *, u16, s32, u32, s32);
    void (*event_handler)(struct Net *, struct Peer *, s32, s32, s32);
    s32 ack_list;
    s32 handler_context;
    struct Peer *next;
} Peer;

typedef struct Net {
    u8 *socket;
    u8 _p4[0xC - 0x4];
    Peer *connections;
    void *address_query;
    u8 _p14[0x2C - 0x14];
    Queue datagram_queue;
    u8 _p3C[0x44 - 0x3C];
    s32 f44;
    u8 _p48[0x4C - 0x48];
    s32 last_flush_time[2];
    s32 flush_requested;
    u8 _p58[0x70 - 0x58];
    u32 flush_interval_ms;
    u8 _p74[0x84 - 0x74];
    s32 address_lookup_pending;
    u8 _p88[0xA0 - 0x88];
    void (*datagram_handler)(struct Net *, A8, s32, u8 *, u16, s32);
    u8 _pA4[0xAC - 0xA4];
    s32 datagram_context;
} Net;

typedef struct Type1 {
    u8 pad0[0x50];
    void (*f50)(s32, s32);
} Type1;

extern Type1 *net_callbacks;
extern void *memcpy(void *, const void *, unsigned int);
extern s32 libc_memset(void *, s32, s32);
extern s32 net_address_query_update(void *);
extern s32 net_clock_elapsed_ms(void *, u32 *);
extern s32 net_conn_send_waiting_packets(Net *);
extern s32 net_clock_get(void *);
extern s32 rt_socket_update(void);
extern s32 net_endpoint_receive(Net *);
extern s32 net_conn_send_queued(Net *, Peer *);
extern void net_queue_free_all(s32 *);
extern void net_queue_destroy(Queue *);
extern s32 dme_heap_free(s32 *);
extern s32 rt_socket_send_to(u8 *, Type2, s32, s32, s32, s32 *);
extern s32 net_clock_read(void *);
extern u16 net_packet_get_sequence(u8 *);
extern s32 net_queue_free_packet(Queue *, void *);
extern void net_endpoint_remove_connection(Net *, Peer *);

static inline void hdr_read(u8 *d, u16 *flags, u16 *hl, u16 *len) {
    ((HeaderBytePair *)flags)->low = ((HeaderBytePair *)d)->low;
    ((HeaderBytePair *)flags)->high = ((HeaderBytePair *)d)->high;
    *flags &= 0xF800;
    if (*flags & 0x6000) {
        *hl = 4;
    } else {
        *hl = 2;
    }
    ((HeaderBytePair *)len)->low = ((HeaderBytePair *)d)->low;
    ((HeaderBytePair *)len)->high = ((HeaderBytePair *)d)->high;
    *len &= 0x7FF;
}

s32 net_endpoint_update(Net *endpoint) {
    KeepAlivePacket buf;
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
    if (endpoint->address_query != 0) {
        net_address_query_update(endpoint->address_query);
    }
    if (endpoint->address_lookup_pending != 0) {
        return 0;
    }
    if (endpoint->f44 != 0) {
        net_clock_elapsed_ms(endpoint->last_flush_time, &elapsed_ms);
        if (elapsed_ms >= endpoint->flush_interval_ms || endpoint->flush_requested != 0) {
            result = net_conn_send_waiting_packets(endpoint);
            if (result != 0) {
                return result;
            }
            net_clock_get(endpoint->last_flush_time);
            endpoint->flush_requested = 0;
        }
    }
    rt_socket_update();
    result = net_endpoint_receive(endpoint);
    if (result != 0) {
        return result;
    }
    connection = endpoint->connections;
    while (connection != 0) {
        if (connection->state != 0) {
            result = net_conn_send_queued(endpoint, connection);
            if (result != 0) {
                return result;
            }
        }
        notify = 0;
        switch (connection->state) {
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
                net_queue_destroy(&connection->receive_queue);
                dme_heap_free(&connection->ack_list);
                if (net_callbacks != 0) {
                    net_callbacks->f50(-1, connection->f74);
                }
                dead_connection = connection;
            }
            break;
        case 6:
            net_clock_elapsed_ms(connection->f34, &elapsed_ms);
            if (elapsed_ms > 2000) {
                connection->state = 5;
            }
            break;
        case 7:
            connection->state = 5;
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
                connection->state = 3;
            }
            break;
        case 12:
            connection->state = 0xD;
            notify = 1;
            event_code = 1;
            break;
        case 13:
            net_clock_elapsed_ms(connection->last_keepalive_time, &elapsed_ms);
            if (elapsed_ms > 2000) {
                libc_memset(&buf, 0, 6);
                buf.f0 |= connection->id & 0x3FF;
                rt_socket_send_to(endpoint->socket, connection->address, connection->port, (s32)&buf, 6, &cnt);
                net_clock_read(connection->last_keepalive_time);
            }
            net_clock_elapsed_ms(connection->f34, &elapsed_ms);
            if (connection->timeout_ms < elapsed_ms) {
                connection->state = 3;
                break;
            }
            queued = &connection->receive_queue ? connection->receive_queue.head : 0;
            while (queued != 0) {
                finished = 0;
                if (queued->f0 != 0) {
                    len1 = 0;
                    d = queued ? queued->data : 0;
                    ok = 0;
                    if (*(u16 *)d & 0x4000) {
                        if (net_packet_get_sequence(d) == connection->delivered_sequence + 1) {
                            ok = 1;
                            connection->delivered_sequence = net_packet_get_sequence(d);
                            if (connection->delivered_sequence == 0xFFFF) {
                                connection->delivered_sequence = 0;
                            }
                        }
                    } else {
                        ok = 1;
                    }
                    if (ok) {
                        hdr_read(d, &flags1, &hl1, &len1);
                        payload = d + hl1;
                        memcpy(&tag, payload + len1, 4);
                        if (connection->receive_handler != 0) {
                            connection->receive_handler(endpoint, connection, payload, len1, connection->f70, tag, connection->handler_context);
                        }
                        finished = queued;
                    }
                }
                queued = queued->next;
                if (finished != 0) {
                    net_queue_free_packet(&connection->receive_queue, finished);
                }
            }
            break;
        }
        if (notify) {
            if (connection->event_handler != 0) {
                connection->event_handler(endpoint, connection, event_code, connection->f4, connection->handler_context);
            } else {
                connection->state = 5;
            }
        }
        connection = connection->next;
        if (dead_connection != 0) {
            net_endpoint_remove_connection(endpoint, dead_connection);
            libc_memset(dead_connection, 0, 0x90);
        }
    }
    queued = &endpoint->datagram_queue ? endpoint->datagram_queue.head : 0;
    while (queued != 0) {
        finished = 0;
        if (queued != 0 && queued->f0 != 0) {
            d = queued->data + sizeof(Addr);
            len2 = 0;
            ad = (Addr *)queued->data;
            hdr_read(d, &flags2, &hl2, &len2);
            finished = queued;
            endpoint->datagram_handler(endpoint, ad->a, ad->port, d + hl2, len2, endpoint->datagram_context);
        }
        queued = queued ? queued->next : 0;
        if (finished != 0) {
            net_queue_free_packet(&endpoint->datagram_queue, finished);
        }
    }
    return 0;
}

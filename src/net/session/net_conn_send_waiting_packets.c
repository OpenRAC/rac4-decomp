/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b[8]; } NetAddress;

typedef struct Packet {
    s32 size;
    struct Packet *next;
    u8 pad08[0xE];
    s16 header;
} Packet;

typedef struct {
    u8 pad00[0xC];
    Packet *first;
} List;

typedef struct {
    s32 socket;
    u8 pad04[0x38];
    List list;
    u8 pad4C[0x2C];
    u16 id;
    u8 pad7A[0x12];
    NetAddress address;
    u8 pad94[8];
    s32 port;
} Conn;

extern s32 rt_socket_send_to(s32, NetAddress, s32, s16 *, s32, s32 *);
extern void net_queue_free_packet(void *, void *);

/* Sends every packet that waits in the list and takes it out; stops at the first one that does not go out whole. */
s32 net_conn_send_waiting_packets(Conn *conn) {
    s32 sent = 0;
    Packet *packet = 0;
    Packet *next;

    if (&conn->list != 0) {
        packet = conn->list.first;
    }
    if (packet != 0) do {
        Packet *done = 0;

        if (packet->size != 0) {
            s16 *header = packet != 0 ? &packet->header : (s16 *)0xE;
            u16 size;

            s16 id = conn->id & 0x3FF;

            id |= 0x8000;
            size = (u16)packet->size - 0x12;
            *header = id;
            if (rt_socket_send_to(conn->socket, conn->address, conn->port, header, size, &sent) != 0) {
                break;
            }
            done = packet;
            if (size != sent) {
                break;
            }
        }
        next = packet->next;
        if (done != 0) {
            net_queue_free_packet(&conn->list, done);
        }
        packet = next;
    } while (next != 0);
    return 0;
}

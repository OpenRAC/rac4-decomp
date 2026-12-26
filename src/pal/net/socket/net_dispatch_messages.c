/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Ring Ring;

typedef struct {
    s32 command;
    s32 words[4];
    union {
        struct { u8 *first, *second; s32 firstSize, secondSize; } early;
        struct { s32 pad; u8 *first, *second; s32 firstSize, secondSize; } late;
    } spans;
} Message;

extern s32 net_send_ring_ntsc;
extern Ring *net_receive_ring;
extern void net_ring_flush_send(s32);
extern s32 net_ring_read(Ring *, u8 **, s32 *, u8 **, s32 *);
extern s32 net_ring_release(Ring *, u8 *, u8 *);
extern s32 net_apply_create_reply(Message *);
extern s32 net_apply_open_reply(Message *);
extern s32 net_apply_receive_ack(Message *);
extern s32 net_enqueue_receive(Message *);
extern s32 net_apply_control_reply(Message *);

/* Handle every waiting message. Commands 6 to 8 keep the message's memory; all others give it back to the ring. */
s32 net_dispatch_messages(void)
{
    u8 *packet;
    s32 size;
    u8 *rest;
    s32 remaining;
    s32 status;

    packet = NULL;
    rest = NULL;
    size = 0;
    remaining = 0;
    net_ring_flush_send(net_send_ring_ntsc);
    for (;;) {
        Message *message;

        status = net_ring_read(net_receive_ring, &packet, &size, &rest, &remaining);
        if (packet == NULL || size <= 0)
            return status;
        message = (Message *)packet;
        switch (message->command) {
        case 1:
            net_apply_create_reply(message);
            net_ring_release(net_receive_ring, packet, rest);
            break;
        case 3:
            net_apply_open_reply(message);
            net_ring_release(net_receive_ring, packet, rest);
            break;
        case 14:
        case 15:
        case 16:
            net_apply_receive_ack(message);
            net_ring_release(net_receive_ring, packet, rest);
            break;
        case 6:
        case 7:
        case 8:
            message->spans.late.first = packet;
            message->spans.late.second = rest;
            message->spans.late.firstSize = size;
            message->spans.late.secondSize = remaining;
            net_enqueue_receive((Message *)packet);
            continue;
        case 13:
            message->spans.early.first = packet;
            message->spans.early.second = rest;
            message->spans.early.firstSize = size;
            message->spans.early.secondSize = remaining;
            net_apply_control_reply((Message *)packet);
            net_ring_release(net_receive_ring, packet, rest);
            break;
        case 0:
        default:
            net_ring_release(net_receive_ring, packet, rest);
            break;
        }
    }
}

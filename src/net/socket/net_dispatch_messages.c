/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Message {
    u32 type;
    u8 pad4[0x10];
    union {
        struct { void *first; u8 *second; s32 length; s32 rest; } short_;
        struct { s32 f0; void *first; u8 *second; s32 length; s32 rest; } long_;
    } from;
} Message;

extern s32 net_receive_ring;
extern s32 net_send_ring;
extern s32 net_ring_flush_send(s32);
extern s32 net_ring_read(s32, Message **, s32 *, u8 **, s32 *);
extern s32 net_ring_release(s32, Message *, u8 *);
extern s32 net_apply_create_reply(Message *);
extern s32 net_apply_open_reply(Message *);
extern s32 net_enqueue_receive(Message *);
extern s32 net_apply_control_reply(Message *);
extern s32 net_apply_receive_ack(Message *);

/* Flushes the outgoing ring and hands every message of the incoming one to the handler of its type. */
s32 net_dispatch_messages(void) {
    Message *message;
    s32 length;
    u8 *second;
    s32 rest;
    s32 result;

    message = 0;
    second = 0;
    length = 0;
    rest = 0;
    net_ring_flush_send(net_send_ring);
    for (;;) {
        Message *current;

        result = net_ring_read(net_receive_ring, &message, &length, &second, &rest);
        current = message;
        if (current == 0 || length <= 0) return result;
        switch (current->type) {
        case 1:
            net_apply_create_reply(current);
            net_ring_release(net_receive_ring, message, second);
            break;
        case 3:
            net_apply_open_reply(current);
            net_ring_release(net_receive_ring, message, second);
            break;
        case 14:
        case 15:
        case 16:
            net_apply_receive_ack(current);
            net_ring_release(net_receive_ring, message, second);
            break;
        case 6:
        case 7:
        case 8:
            current->from.long_.first = current;
            current->from.long_.second = second;
            current->from.long_.length = length;
            current->from.long_.rest = rest;
            net_enqueue_receive(message);
            continue;
        case 13:
            current->from.short_.first = current;
            current->from.short_.second = second;
            current->from.short_.length = length;
            current->from.short_.rest = rest;
            net_apply_control_reply(message);
            net_ring_release(net_receive_ring, message, second);
            break;
        case 0:
        default:
            net_ring_release(net_receive_ring, message, second);
            break;
        }
    }
}

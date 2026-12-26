/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 length_flags; u16 f2; } Hdr;
typedef struct { void *data; s32 size; } Vec;
typedef struct { Vec v[8]; u32 total; s32 count; } Msg;
typedef struct { u32 f0; u32 f4; u8 data[0x12]; } Pkt;
typedef struct { char _p0[0x3C]; s32 list[2]; void *f44; char _p48[0x54 - 0x48]; s32 flush_requested; char _p58[0x6C - 0x58]; u32 max_payload_size; } Obj;

extern void *net_queue_last(void *arg0);
extern void net_packet_write_header(Obj *o, void *peer, u16 flags, s32 len, Hdr *h);
extern s32 net_queue_packet(void *, void *, Msg *, s32, s32);
extern s32 net_queue_append_message(s32 unused, s32 a, u16 flags, Pkt *p, Msg *o);

/* Send a message: append it to the last queued packet, or send it behind a new header. */
s32 net_endpoint_broadcast(Obj *endpoint, u16 send_flags, Msg *spans)
{
    struct { u16 len; u16 type; u16 size; u16 min; } h;
    Hdr header;
    Hdr tmp;
    Pkt *queued;
    u8 *raw;
    s32 result;

    h.min = 0;
    if (!endpoint) {
        return 0xD2F2;
    }
    if (!spans) {
        return 2;
    }
    if (spans->total == 0 || endpoint->max_payload_size < spans->total) {
        return 2;
    }
    if (send_flags & 0x4000) {
        return 2;
    }
    send_flags &= 0x7FFF;
    if (!endpoint->f44) {
        return 0;
    }
    if (send_flags & 0x1000) {
        endpoint->flush_requested = 1;
    }
    queued = net_queue_last(endpoint->list);
    if (queued) {
        raw = (u8 *)queued + 0x18;
        ((u8 *)&h.len)[0] = raw[0];
        ((u8 *)&h.len)[1] = raw[1];
        h.len &= 0x7FF;
        ((u8 *)&h.type)[0] = raw[0];
        ((u8 *)&h.type)[1] = raw[1];
        h.type &= 0xF800;
        if (h.type & 0x6000) {
            h.size = 4;
        } else {
            h.size = 2;
        }
        if (send_flags & 0x6000) {
            h.min = 4;
        } else {
            h.min = 2;
        }
        if (queued->f0 != 0 && h.size < queued->f0 && h.size >= h.min && endpoint->max_payload_size >= h.len + spans->total + h.size) {
            result = net_queue_append_message((s32)endpoint, (s32)endpoint->list, send_flags, queued, spans);
            if (result == 0) {
                goto fail;
            }
            goto done;
        }
    } else {
        net_packet_write_header(endpoint, 0, send_flags, spans->total, &header);
        ((u8 *)&tmp)[0] = ((u8 *)&header)[0];
        ((u8 *)&tmp)[1] = ((u8 *)&header)[1];
        tmp.length_flags &= 0xF800;
        if (tmp.length_flags & 0x6000) {
            h.size = 4;
        } else {
            h.size = 2;
        }
        if (spans->count < 8) {
            spans->v[spans->count].data = &header;
            spans->v[spans->count].size = h.size;
            spans->total += h.size;
            spans->count++;
        }
        result = net_queue_packet(endpoint, endpoint->list, spans, send_flags, 0);
        if (result) {
            goto done;
        }
        spans->count--;
        spans->total -= spans->v[spans->count].size;
    }
fail:
    result = 0;
done:
    return result;
}

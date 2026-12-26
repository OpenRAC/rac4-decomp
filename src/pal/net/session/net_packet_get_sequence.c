/* cflags: @ee296 -O2 -G0 */
/* The caller only matches when the halfword reader is compiled in the same file. */
#include "common.h"
#include "names/pal/net.h"

typedef struct PendingPacket {
    s32 used;
    struct PendingPacket *next;
    u8 pkt[4];
} PendingPacket;

typedef struct {
    s32 f0;
    u8 pad4[0x2C];
    PendingPacket *f30;
    u8 pad34[0x32];
    u16 f66;
    u16 f68;
} Type2;

/* Reads the sequence halfword at offset 2. */
u16 net_packet_get_sequence(u8 *data) {
    u8 buf[2];

    buf[0] = data[2];
    buf[1] = data[3];
    return *(u16 *)buf;
}

s32 net_connection_check_duplicate(Type2 *p, u8 *data, s32 *found) {
    u16 flags;
    u16 nodeFlags;
    u16 seq;
    PendingPacket *node;
    s32 ret = 2;
    *found = 0;
    if (p == 0)
        goto out;
    ((u8 *)&flags)[0] = data[0];
    ((u8 *)&flags)[1] = data[1];
    flags &= 0xF800;
    if (p->f0 == 0)
        goto done;
    if (flags & 0x4000) {
        seq = net_packet_get_sequence(data);
        if (p->f68 >= 0x7FFF) {
            if (seq <= p->f68 - 0x7FFF || seq > p->f68)
                goto list;
            *found = 1;
            return 0;
        } else {
            if (seq > p->f68 && seq <= p->f68 + 0x7FFF)
                goto list;
            *found = 1;
            return 0;
        }
    list:
        node = 0;
        if ((u32)p + 0x24 != 0)
            node = p->f30;
        for (; node != 0; node = node->next) {
            u8 *buf;
            if (node->used == 0)
                continue;
            buf = node->pkt;
            ((u8 *)&nodeFlags)[0] = buf[0];
            ((u8 *)&nodeFlags)[1] = buf[1];
            nodeFlags &= 0xF800;
            if ((flags & 0x4000) && (nodeFlags & 0x4000) && seq == net_packet_get_sequence(buf)) {
                *found = 1;
                break;
            }
        }
    } else if (flags & 0x2000) {
        if ((s16)(p->f66 - net_packet_get_sequence(data)) >= 0) {
            *found = 1;
            if (p->f66 < 0x7FFF && (s16)net_packet_get_sequence(data) < 0) {
                p->f66 = net_packet_get_sequence(data);
                *found = 0;
            }
        }
    }
done:
    ret = 0;
out:
    return ret;
}

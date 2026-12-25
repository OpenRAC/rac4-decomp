/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u32 lookupCount;
    s32 active;
    u8 pad08[8];
    u32 count;
    u32 stride;
    u8 pad18[0x30];
    s32 (*notify)(void *);
    void *f4C;
    u8 pad50[0x28];
    u8 id;
    u8 f79;
    u8 pad7A[2];
    u32 f7C;
    u8 pad80[8];
    u16 *keys;
    u16 *lookup;
    u8 *slots;
} NetRoom;

extern NetRoom *net_media_get_session(void *);

typedef struct {
    u32 f0;
    void *f4;
    u16 f8;
    u16 fA;
} Slot;

typedef struct {
    u8 pad0[0x474];
    s32 f474;
} Sess;

typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u32 f4;
} Packet;
typedef struct {
    u8 pad0[0x14];
    s32 (*f14)(s32, u16 *);
    s32 (*f18)(s32, u16 *);
    u8 pad1C[0x54];
    s32 (*f70)(s32, u8, u32 *);
} Api;
typedef struct {
    void *p;
    s32 len;
} Ent;
typedef struct {
    Ent entries[8];
    s32 total;
    s32 count;
} Iov;
typedef struct {
    u32 bits[8];
    s32 f20;
    s32 f24;
} Bitmap;
typedef struct {
    s32 status;
    u32 type;
    Bitmap map;
} Request;

extern Api *net_transport_api;
extern void media_packet_ring_reset(void *);
extern void *libc_memset(void *, s32, u32);
extern s32 dme_include_recipient(Bitmap *, s32);
extern s32 func_01EA0EB8(s8, u8 *, u8 *, void *);

/* Returns a channel's row of player ids. */
u16 *net_media_get_channel_talkers(void *conn, u32 channel)
{
    NetRoom *media = net_media_get_session(conn);

    if (media == NULL) {
        return (u16 *)media;
    }
    if (media->id == 255 || channel >= media->count || media->keys == NULL) {
        return NULL;
    }
    return media->keys + channel * media->stride;
}

/* On the channel server, gives the requesting member a talker slot (a free one, its own, or the
   one it held), resets that slot's buffer and tells the channel's members. Returns 8, or -1 for
   bad arguments. */
s32 func_01ED1818(Sess *conn, s32 unused1, s32 unused2, Packet *message) {
    u8 flag[2];
    Request request;
    Iov iov;
    Ent *entries;
    s32 *first_length;
    s32 count;
    u16 local_id;
    u16 server_id;
    u32 member_count;
    u32 changed = 0;
    u32 slot;
    u32 i;
    NetRoom *media;
    u16 *talkers;

    if (conn == NULL) {
        return -1;
    }
    if (!message)
        return -1;
    media = net_media_get_session(conn);
    if (media == NULL) {
        return -1;
    }
    if (media->lookupCount <= message->f4)
        return -1;
    net_transport_api->f14(conn->f474, &local_id);
    net_transport_api->f18(conn->f474, &server_id);
    if (local_id != 0xFFFE && local_id == server_id) {
        talkers = net_media_get_channel_talkers(conn, message->f2);
        if (talkers == NULL) {
            return 8;
        }
        slot = media->stride;
        i = media->stride;
        while (i-- > 0) {
            if (talkers[i] == 0xFFFE) {
                if (slot == media->stride && media->f7C != 0) {
                    member_count = 0;
                    net_transport_api->f70(conn->f474, media->id, &member_count);
                    if (member_count > media->stride + 1) {
                        slot = i;
                        continue;
                    }
                }
                slot = i;
                changed = 1;
            } else if (message->f0 == talkers[i]) {
                slot = i;
                changed = 0;
                break;
            } else if (message->f0 == ((Slot *)media->slots)[i].f8) {
                slot = i;
                changed = 1;
                break;
            }
        }
        if (changed == 0) {
            goto done;
        }
        talkers[slot] = message->f0;
        ((Slot *)media->slots)[slot].f8 = 0xFFFE;
        media_packet_ring_reset(((Slot *)media->slots)[slot].f4);

        flag[1] = 0x1F;
        entries = iov.entries;
        first_length = &entries[0].len;
        iov.count = 0;
        iov.total = 0;
        flag[0] = 0;
        *first_length = sizeof(*message);
        entries[0].p = message;
        count = ++iov.count;
        iov.total += sizeof(*message);
        if (count < 8) {
            iov.entries[count].len = sizeof(flag);
            iov.entries[count].p = flag;
            iov.total += sizeof(flag);
            iov.count++;
        }
        libc_memset(&request, 0, sizeof(request));
        request.type = 0x100;
        request.map.f24 = media->lookupCount;
        for (i = 0; i < media->lookupCount; i++) {
            if (media->lookup[i] != 0xFFFE) {
                dme_include_recipient(&request.map, media->lookup[i]);
            }
        }
        func_01EA0EB8(0x50, (u8 *)conn, (u8 *)&request, entries);
    }
done:
    return 8;
}

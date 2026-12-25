/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { void *p; s32 n; } Type1;
typedef struct {
    Type1 f0[8];
    s32 f40;
    s32 f44;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    void *f10;
} Type3;

typedef struct {
    u8 *f0;
    s32 f4;
    s32 f8;
    s8 fC;
    void *f10;
} Type4;

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    s32 f54;
    void (*f58)(Type3 *);
    void *f5C;
    s32 f60[2];
    s32 (*f68)(Type4 *);
    void *f6C;
    s32 f70[2];
    u8 f78;
    u8 pad79[0x1B];
    u8 *f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
} Type5;

typedef struct {
    u8 pad0[0x474];
    void *f474;
} Type6;

typedef struct {
    s32 f0[28];
    s32 (*f70)(s32, u8, u32 *);
    s32 f74;
    s32 (*f78)(s32, u8, s32, u16, s32, Type2 *);
} Type7;

typedef struct {
    s32 (*f0)(s32, s32, s32, s32, s32, u8 *);
} Type8;

extern Type7 *net_transport_api;
extern Type8 *net_video_codec_api;
extern s32 dme_map_transport_error(s32);
extern void dme_peer_flags(s8, u16 *);
extern Type5 *net_media_get_session(Type6 *);

static __inline__ void set_sound(Type3 *sound, s32 a, s32 b, s32 c, void *d) {
    sound->f0 = a;
    sound->f4 = b;
    sound->f8 = c;
    sound->f10 = d;
    sound->fC = 0;
}

/* Makes a list that names one piece of memory. */
static __inline__ void one_piece(Type2 *list, u8 *data, s32 size) {
    list->f44 = 0;
    list->f40 = 0;
    list->f0[list->f44].p = data;
    list->f0[list->f44].n = size;
    list->f40 += size;
    list->f44++;
}

/* Sends local video on the current channel: captures a frame and encodes it, or takes already
   encoded data from the other capture callback, and sends it in pieces of 0x1F8 bytes with the
   first and last marked. Returns 0 or an error code. */
s32 func_01ED0EA0(Type6 *conn) {
    Type2 list;
    Type3 planes;
    Type4 encoded;
    u16 word;
    u32 member_count;
    Type5 *media;
    s32 sent = 0;
    s32 result;
    s32 size;
    s32 end;
    s32 flags;
    s32 count;

    media = net_media_get_session(conn);
    if (media == 0) {
        return 0x1E;
    }
    result = dme_map_transport_error(net_transport_api->f70(conn->f474, media->f78, &member_count));
    if (result != 0) {
        return result;
    }
    if (media->f58 != 0 && member_count >= 2) {
        set_sound(&planes, media->fA0, media->fA4, media->fA8, media->f5C);
        media->f58(&planes);
        if (planes.fC == 0) {
            goto done;
        }
        size = net_video_codec_api->f0(media->f50, media->f54, media->fA0, media->fA4, media->fA8, media->f94);
        if (size <= 0) {
            return 0;
        }
        do {
            if (sent == 0) {
                flags = 1;
                end = 0x1F8;
            } else {
                end = sent + 0x1F8;
                flags = end < size ? 0 : 2;
            }
            count = size < end ? size - sent : 0x1F8;
            flags |= 8;
            one_piece(&list, media->f94 + sent, count);
            sent += count;
            result = dme_map_transport_error(net_transport_api->f78(conn->f474, media->f78, 1, 0, flags, &list));
            if (result != 0) {
                return result;
            }
        } while (sent < size);
    } else if (media->f68 != 0 && member_count >= 2) {
        encoded.f0 = media->f94;
        encoded.f4 = media->f98;
        encoded.fC = 0;
        encoded.f10 = media->f6C;
        encoded.f8 = 0;
        media->f68(&encoded);
        size = (s32)encoded.f8;
        if (size <= 0) {
            return 0;
        }
        dme_peer_flags(encoded.fC, &word);
        while (sent < size) {
            if (sent == 0) {
                flags = 3;
                end = 0x1F8;
            } else {
                end = sent + 0x1F8;
                flags = end < size ? 0 : 4;
            }
            count = size < end ? size - sent : 0x1F8;
            flags |= 8;
            one_piece(&list, media->f94 + sent, count);
            sent += count;
            result = dme_map_transport_error(net_transport_api->f78(conn->f474, media->f78, 2, word, flags, &list));
            if (result != 0) {
                return result;
            }
        }
    }
done:
    return 0;
}

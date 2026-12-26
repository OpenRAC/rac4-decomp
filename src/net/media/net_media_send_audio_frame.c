/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 *data;
    s32 length;
} Piece;

typedef struct {
    Piece piece[8];
    s32 total;
    s32 count;
} Gather;

typedef struct {
    u32 type;
    u8 *data;
    char _p8[4];
    u32 length;
    s8 link;
} Message;

typedef struct {
    char _p0[0x78];
    u8 id;
    char _p79[7];
    u8 lock[0x1C];
    void *stream;
} Room;

typedef struct {
    char _p0[0x474];
    s32 connection;
} Session;

typedef struct {
    char _p0[0x78];
    s32 (*send)(s32, u8, s32, u16, u8, Gather *);
} Api;

extern Api *net_transport_api;
static __inline__ void gather_put(Gather *g, u8 *data, s32 length) {
    g->piece[g->count].length = length;
    g->total += length;
    g->count++;
    g->piece[g->count - 1].data = data;
}


extern u8 net_media_audio_send_buffer[];
extern Room *net_media_get_session(Session *);
extern s32 dme_peer_flags(s8, u16 *);
extern s32 dme_map_transport_error(s32);
extern s32 net_clock_get(void *);
extern s32 media_codec_get_type(void *);
extern void media_codec_destroy(void *);
extern void *media_codec_create(u32, s32);
extern s32 media_codec_reset(void *);
extern s32 media_codec_get_output_block_size(void *);
extern s32 media_codec_process(void *, const u8 *, s32, u8 *, s32);

/* Sends a message over the session room: plain types in pieces of at most 248 bytes, the others
   through the room's compressing stream. */
s32 net_media_send_audio_frame(Session *conn, Message *message) {
    Gather gather;
    u16 sequence = 0;
    Room *media;
    s32 error;

    media = net_media_get_session(conn);
    if (media == NULL) {
        return 0x17;
    }
    if (message->type < 2) {
        u8 *data = message->data;
        u32 chunk;

        while (message->length != 0) {
            s32 *length;
            chunk = message->length;
            if (chunk > 0xF8) {
                chunk = 0xF8;
            }

            gather.count = 0;
            gather.total = 0;
            length = &gather.piece[0].length;
            *length = chunk;
            gather.total += chunk;
            gather.piece[0].data = data;
            gather.count++;
            data += chunk;
            dme_peer_flags(message->link, &sequence);
            error = dme_map_transport_error(net_transport_api->send(conn->connection, media->id, 0, sequence, message->type, &gather));
            if (error != 0) {
                return error;
            }
            message->length -= chunk;
        }
        /* FAKEMATCH: a dead store, deleted by the flow pass. It makes the last use of chunk the later one in the second cse pass, which then
         * compares chunk and not the loaded length (canon_reg keeps the register that lives longest). */
        chunk = 0;
    } else {
        s32 capacity;

        if (media->stream != NULL) {
            if (message->type != media_codec_get_type(media->stream)) {
                media_codec_destroy(media->stream);
                media->stream = NULL;
                media->stream = media_codec_create(message->type, 1);
                media_codec_reset(media->stream);
            }
        } else {
            media->stream = media_codec_create(message->type, 1);
            media_codec_reset(media->stream);
        }
        if (media->stream == NULL) {
            return 0x16;
        }
        capacity = media_codec_get_output_block_size(media->stream) * 4;
        {
        u8 *output = net_media_audio_send_buffer;
        {
        s32 size;
        do {
            size = media_codec_process(media->stream, message->data, message->length, output, capacity);
            message->length = 0;
            if (size != 0) {
                gather.count = 0;
                gather.total = 0;
                gather_put(&gather, output, size);
                error = dme_map_transport_error(net_transport_api->send(conn->connection, media->id, 0, 0, message->type, &gather));
                if (error != 0) {
                    return error;
                }
            }
        } while (size != 0);
        }
        }
    }
    net_clock_get(media->lock);
    return 0;
}

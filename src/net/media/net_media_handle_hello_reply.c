/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u16 member_id;
    u16 pad2;
    u32 client_index;
} Slot;

typedef struct {
    u32 client_limit;
    u8 pad[0x88];
    u16 *member_ids;
} Ctx;

extern Ctx *net_media_get_session(s32);

/* Message handler for a hello reply: stores the sender's transport id for its client index.
   Returns the 8 bytes read, or -1. */
s32 net_media_handle_hello_reply(s32 conn, s32 arg1, s32 arg2, Slot *message) {
    Ctx *media;
    u32 client;

    if (conn == 0)
        return -1;
    if (message == 0)
        return -1;
    media = net_media_get_session(conn);
    if (media == 0)
        return -1;
    client = message->client_index;
    if (client >= media->client_limit)
        return -1;
    media->member_ids[client] = message->member_id;
    return 8;
}

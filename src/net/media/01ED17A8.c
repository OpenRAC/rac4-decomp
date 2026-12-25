/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u16 unk0;
    u16 pad2;
    u32 unk4;
} Slot;

typedef struct {
    u32 unk0;
    u8 pad[0x88];
    u16 *unk8C;
} Ctx;

extern Ctx *net_media_get_session(s32);

/* Message handler for a hello reply: stores the sender's transport id for its client index.
   Returns the 8 bytes read, or -1. */
s32 func_01ED17A8(s32 conn, s32 arg1, s32 arg2, Slot *message) {
    Ctx *media;
    u32 client;

    if (conn == 0)
        return -1;
    if (message == 0)
        return -1;
    media = net_media_get_session(conn);
    if (media == 0)
        return -1;
    client = message->unk4;
    if (client >= media->unk0)
        return -1;
    media->unk8C[client] = message->unk0;
    return 8;
}

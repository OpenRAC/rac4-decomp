/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    u32 handle;
    u8 pad04[0x9C];
    u8 *context;
    u8 padA4[4];
    void (*notify)(s32, s32, s32, s32);
} EventSession;

extern s32 dme_read_le16(u8 *, u16 *);
extern s32 net_session_is_index_valid(u32);

/* Forward the remaining span to the registered callback. */
s32 net_session_handle_app_message(EventSession *session, s32 event, u8 *data, u32 size)
{
    u16 id;
    u32 handle;
    u32 used = 0;
    s32 source;
    u32 one = 1;
    u8 *remaining = data;

    if ((u32)event - 2 >= 3 && event != 50 && event != 51 && event != 52 && event != 10) {
        return 2;
    }
    source = 0xFFFF;
    if (event != 10) {
        if (!(one < size)) {
            return 0xCB20;
        }
        dme_read_le16(data, &id);
        source = id;
        remaining = data + 2;
        used = 2;
    }
    if (session->notify != NULL) {
        handle = session->handle;
        session->notify((s32)session->context, source, (s32)remaining, size - used);
        if (net_session_is_index_valid(handle) == 0) {
            return 0xCB23;
        }
    }
    return 0;
}

/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

void *net_media_get_session();
void net_media_leave_channel(s32, u8);
void net_media_session_destroy(s32);

/* Shuts the media session down: leaves the channel, clears the active flag and frees it. Returns
   0, or 0x17 when there is none. */
s32 net_media_shutdown(s32 conn) {
    s32 result;
    u8 *media;

    media = net_media_get_session();
    result = 0x17;
    if (media != NULL) {
        if (media[0x78] != 0xFF) {
            net_media_leave_channel(conn, media[0x78]);
        }
        *(s32 *)(media + 4) = 0;
        net_media_session_destroy(conn);
        result = 0;
    }
    return result;
}

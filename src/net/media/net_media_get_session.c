/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/net.h"

typedef struct MediaSession {
    char pad0[4];
    s32 active;
} MediaSession;

typedef struct MediaConnection {
    char pad0[0x488];
    MediaSession *media;
} MediaConnection;

/* Returns the connection's media session if it exists and is active, else NULL. */
MediaSession *net_media_get_session(MediaConnection *conn) {
    MediaSession *media;

    if (conn != NULL) {
        media = conn->media;
        if (media != NULL && media->active != 0) {
            return media;
        }
    }
    return NULL;
}

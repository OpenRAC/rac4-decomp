/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/net.h"

typedef struct Type2 {
    char pad0[4];
    s32 f4;
} Type2;

typedef struct Type1 {
    char pad0[0x488];
    Type2 *f488;
} Type1;

/* Returns the connection's media session if it exists and is active, else NULL. */
Type2 *net_media_get_session(Type1 *conn) {
    Type2 *media;

    if (conn != NULL) {
        media = conn->f488;
        if (media != NULL && media->f4 != 0) {
            return media;
        }
    }
    return NULL;
}

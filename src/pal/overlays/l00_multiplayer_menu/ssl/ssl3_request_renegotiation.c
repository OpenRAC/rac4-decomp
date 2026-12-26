#include "common.h"
#include "names/pal/levels.h"

typedef struct Ssl3State {
    u64 flags;
    u8 pad08[0x10C];
    s32 renegotiate;
} Ssl3State;

typedef struct SslConnection {
    u8 pad00[0x20];
    s32 handshake_func;
    u8 pad24[0x30];
    Ssl3State *s3;
} SslConnection;

/* Set the child state when the object is active and the child is clear. */
s32 ssl3_request_renegotiation(SslConnection *object)
{
    Ssl3State *child;
    if (object->handshake_func == 0) {
        return 1;
    }
    child = object->s3;
    if ((s32)(child->flags & 1) == 0) {
        child->renegotiate = 1;
        return 1;
    }
    return 0;
}

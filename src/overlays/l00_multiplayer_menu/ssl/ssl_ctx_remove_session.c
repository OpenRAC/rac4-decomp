/* cflags: @ee29 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char str_ssl_sess_c[];

typedef struct SslSession SslSession;
struct SslSession {
    char _p0[0x44];
    s32 session_id_length;
};

s32 crypto_lock(s32, s32, s32, s32);
s32 ssl_remove_session_locked(s32, void *);


/* Removes a session from the context's cache under the cache lock. Returns 0 for a missing
   session or one with an empty session ID. */
s32 ssl_ctx_remove_session(s32 ctx, SslSession *session) {
    s32 removed;
    char *lock_file;

    if ((session != NULL) && (session->session_id_length != 0)) {
        lock_file = str_ssl_sess_c;
        crypto_lock(9, 0xC, (s32) lock_file, 0x14B);
        removed = ssl_remove_session_locked(ctx, session);
        crypto_lock(0xA, 0xC, (s32) lock_file, 0x14D);
    } else {
        removed = 0;
    }
    return removed;
}

/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004CBCF0 */

typedef struct SslContext {
    s32 pad[7];
    s64 *sessions;
} SslContext;

typedef struct FlushParams {
    SslContext *ctx;
    s32 time;
    s64 *sessions;
} FlushParams;

extern s32 ssl_time_new(void);
extern void func_00521010(s32, s32, s32, s32);
extern void *ssl_time_now(void *);
extern void func_00520F68(s32);
extern s32 crypto_lock(s32, s32, void *, s32);
extern void lh_doall_arg(void *, void (*)(void *, void *), void *);
extern void ssl_session_flush_if_expired(void *, void *);
extern s32 ssl_flush_all_time_string[];
extern char str_ssl_sess_c[];

/* Flushes expired sessions while automatic table shrinking is disabled. */
void ssl_ctx_flush_sessions(SslContext *arg0, s32 arg1)
{
    FlushParams context;
    s64 saved;

    context.ctx = arg0;
    context.time = ssl_time_new();
    context.sessions = arg0->sessions;
    if (context.sessions != 0) {
        if (arg1 == 0) {
            func_00521010((s32)ssl_flush_all_time_string, 0x11, 2, context.time);
        } else {
            ssl_time_now((void *)context.time);
        }
        crypto_lock(9, 0xC, str_ssl_sess_c, 0x235);
        saved = context.sessions[5];
        context.sessions[5] = 0;
        lh_doall_arg(context.sessions, ssl_session_flush_if_expired, &context);
        context.sessions[5] = saved;
        crypto_lock(0xA, 0xC, str_ssl_sess_c, 0x23A);
        func_00520F68(context.time);
    }
}

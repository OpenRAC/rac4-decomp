/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

#include "pal/menu_packet.h"
#include "pal/menu_time_callbacks.h"
#include "pal/l00_record_iteration.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct FlushParams FlushParams;

struct FlushParams {
    PalMenuPacketContext *ctx;
    TimeValue *time;
    HashTable *sessions;
};

extern const char str_ssl_sess_c[];
extern const char ssl_flush_all_time_string[];
extern TimeValue *func_L00_00520F68__pal(TimeValue *out);
extern TimeValue *ssl_time_new_pal(void);
extern void func_L00_00521468(TimeValue *);
extern s32 ssl_time_parse(const char *, s32, s32, TimeValue *);
extern s32 crypto_lock_pal(s32, s32, const char *, s32);
extern void ssl_session_flush_if_expired(void *, void *);

// Flushes expired sessions from the cache with automatic table shrinking disabled.
void ssl_ctx_flush_sessions(PalMenuPacketContext *arg0, s32 arg1)
{
    FlushParams context;
    u64 lowerLoad;
    const char *file;

    context.ctx = arg0;
    context.time = ssl_time_new_pal();
    context.sessions = arg0->f1C;
    if (context.sessions != NULL) {
        if (arg1 == 0) {
            ssl_time_parse(ssl_flush_all_time_string, 0x11, 2, context.time);
        } else {
            func_L00_00520F68__pal(context.time);
        }
        file = str_ssl_sess_c;
        crypto_lock_pal(9, 12, file, 0x235);
        lowerLoad = context.sessions->lowerLoad;
        context.sessions->lowerLoad = 0;
        lh_doall_arg((PalL00Records *)context.sessions, ssl_session_flush_if_expired, &context);
        context.sessions->lowerLoad = lowerLoad;
        crypto_lock_pal(10, 12, file, 0x23A);
        func_L00_00521468(context.time);
    }
}

/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x18]; u32 f18; char _p18[0x5C]; u8 f78; char _p79[3]; u32 f7C; u8 f80[8]; } Chan;
typedef struct { char _p0[0x474]; s32 f474; } Sess;
extern void net_clock_elapsed_ms(void *, void *);
extern void func_01ED0018(Sess *, s32);
extern s32 func_01ED0488(Sess *);
extern s32 func_01ED0C50(Sess *);
extern s32 func_01ED0EA0(Sess *);
extern s32 func_01ED1188(Sess *);
extern Chan *net_media_get_session(Sess *, s32);

/* Per-frame media work: when `process_streams` is nonzero and a channel is joined, sends audio, plays incoming
   audio, sends video and handles received video; then re-announces membership when its timer has
   passed. */
s32 net_media_update(Sess *conn, s32 process_streams) {
    Chan *media = net_media_get_session(conn, process_streams);
    u32 x;
    s32 r;
    if (media == 0) {
        return 0x17;
    }
    if (process_streams != 0) {
        if (media->f78 == 0xFF) {
            return 0;
        }
        r = func_01ED0488(conn);
        if (r != 0) return r;
        r = func_01ED0C50(conn);
        if (r != 0) return r;
        r = func_01ED0EA0(conn);
        if (r != 0) return r;
        r = func_01ED1188(conn);
        if (r != 0) return r;
    }
    if (media->f7C != 0) {
        net_clock_elapsed_ms(&media->f80, &x);
        if (!(media->f18 < x)) {
            return 0;
        }
        func_01ED0018(conn, 0);
    }
    return 0;
}

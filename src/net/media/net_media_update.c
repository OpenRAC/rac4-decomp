/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x18]; u32 announce_interval_ms; char _p18[0x5C]; u8 current_channel; char _p79[3]; u32 talk_pending; u8 announce_time[8]; } Chan;
typedef struct { char _p0[0x474]; s32 transport_handle; } Sess;
extern void net_clock_elapsed_ms(void *, void *);
extern void net_media_announce_membership(Sess *, s32);
extern s32 net_media_send_audio(Sess *);
extern s32 net_media_receive_audio(Sess *);
extern s32 net_media_send_video(Sess *);
extern s32 net_media_receive_video(Sess *);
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
        if (media->current_channel == 0xFF) {
            return 0;
        }
        r = net_media_send_audio(conn);
        if (r != 0) return r;
        r = net_media_receive_audio(conn);
        if (r != 0) return r;
        r = net_media_send_video(conn);
        if (r != 0) return r;
        r = net_media_receive_video(conn);
        if (r != 0) return r;
    }
    if (media->talk_pending != 0) {
        net_clock_elapsed_ms(&media->announce_time, &x);
        if (!(media->announce_interval_ms < x)) {
            return 0;
        }
        net_media_announce_membership(conn, 0);
    }
    return 0;
}

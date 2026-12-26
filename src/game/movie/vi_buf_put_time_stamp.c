/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B2590 (NTSC-U func_003B23F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct { long pts; long dts; s32 position; s32 length; } TimeStamp;
typedef struct { u8 p0[0x40]; s32 sema; u8 p44[0xC]; TimeStamp *time_stamps; s32 time_stamp_max; s32 time_stamp_count; s32 time_stamp_write; } ViBuf;
extern s32 wait_sema(s32);
extern void signal_sema(s32);
extern s32 vi_buf_trim_time_stamps();
/* Queues a time stamp for the video input ring if the queue has room; stamps with neither a
   presentation nor a decode time are not stored. Returns 1 when there was room. */
s32 vi_buf_put_time_stamp(ViBuf *vi_buf, TimeStamp *time_stamp) {
    s32 had_room = 0;
    wait_sema(vi_buf->sema);
    if (vi_buf->time_stamp_count < vi_buf->time_stamp_max) {
        vi_buf_trim_time_stamps(vi_buf, time_stamp);
        if (time_stamp->pts >= 0 || time_stamp->dts >= 0) {
        vi_buf->time_stamps[vi_buf->time_stamp_write].pts = time_stamp->pts;
        vi_buf->time_stamps[vi_buf->time_stamp_write].dts = time_stamp->dts;
        vi_buf->time_stamps[vi_buf->time_stamp_write].position = time_stamp->position;
        vi_buf->time_stamps[vi_buf->time_stamp_write].length = time_stamp->length;
        vi_buf->time_stamp_count = vi_buf->time_stamp_count + 1;
        vi_buf->time_stamp_write = (vi_buf->time_stamp_write + 1) % vi_buf->time_stamp_max;
        }
        had_room = 1;
    }
    signal_sema(vi_buf->sema);
    return had_room;
}

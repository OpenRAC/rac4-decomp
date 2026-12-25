/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern char *video_decoder;
extern int vi_buf_put_time_stamp(void *, void *);
/* Queues a time stamp on the video decoder's ring, with the data position made relative to the
   ring's start. */
int video_dec_put_time_stamp(char *ring, long pts, long dts, int address, int length)
{
    struct Type1 {
        long a, b;
        int c, d;
    } s;
    s.a = pts;
    s.b = dts;
    s.c = address - *(int *)(ring + 0x48);
    s.d = length;
    return vi_buf_put_time_stamp(video_decoder + 0x48, &s);
}

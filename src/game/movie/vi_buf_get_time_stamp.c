/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B2698 (NTSC-U func_003B24F8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct { long pts; long dts; s32 position; s32 length; } TimeStamp;
typedef struct { u8 *data; u8 p4[4]; s32 block_count; u8 pC[0x2C]; s32 ipu_bp; u8 p3C[4]; s32 sema; u8 p44[0xC]; TimeStamp *time_stamps; s32 time_stamp_max; s32 time_stamp_count; s32 time_stamp_write; } ViBuf;
typedef struct { long pts, dts; } TimePair;
extern s32 wait_sema(s32);
extern void signal_sema(s32);
/* Looks up the queued time stamp that covers the IPU's current read position, returns its
   presentation and decode times (-1 when there is none) and removes it. Returns 1. */
s32 vi_buf_get_time_stamp(ViBuf *vi_buf, TimePair *times) {
    s32 found = 0;
    u32 read_address;
    s32 buffer_size;
    s32 count, i, index;
    u32 ipu_bp;
    s32 bit_offset;
    s32 read_offset, write_index;
    read_address = *(volatile u32 *)0x1000B410;
    ipu_bp = *(volatile u32 *)0x10002020;
    bit_offset = vi_buf->ipu_bp & 0x7F;
    buffer_size = vi_buf->block_count << 11;
    read_address -= (((ipu_bp >> 16) & 3) + ((ipu_bp >> 8) & 0xF)) << 4;
    wait_sema(vi_buf->sema);
    times->pts = -1;
    times->dts = -1;
    read_offset = (read_address + (bit_offset >> 3) + buffer_size - (u32)vi_buf->data) % buffer_size;
    count = vi_buf->time_stamp_count;
    write_index = vi_buf->time_stamp_write;
    for (i = 0; i < count && !found; i++) {
        index = (write_index - count + vi_buf->time_stamp_max + i) % vi_buf->time_stamp_max;
        if ((read_offset + buffer_size - vi_buf->time_stamps[index].position) % buffer_size < vi_buf->time_stamps[index].length) {
            found = 1;
            times->pts = vi_buf->time_stamps[index].pts;
            times->dts = vi_buf->time_stamps[index].dts;
            vi_buf->time_stamps[index].pts = -1;
            vi_buf->time_stamps[index].dts = -1;
            vi_buf->time_stamp_count -= vi_buf->time_stamp_count < 2 ? vi_buf->time_stamp_count : 1;
        }
    }
    signal_sema(vi_buf->sema);
    return 1;
}

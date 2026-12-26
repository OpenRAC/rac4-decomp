/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B1A38 (NTSC-U func_003B1898, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct { s32 data; s32 tags; s32 block_count; u8 pC[0xC]; s32 size; u8 p1C[0x24]; s32 sema; u8 p44[4]; long total_bytes; s32 time_stamps; s32 time_stamp_max; } ViBuf;
typedef struct { s32 w0; s32 max_count; s32 init_count; s32 pad[5]; } SemaParams;
extern s32 create_sema();
extern s32 vi_buf_reset();
/* Sets up the video input ring over its data, tag list and time stamp queue, creates its
   semaphore, resets it and returns 1. */
s32 vi_buf_create(ViBuf *vi_buf, s32 data, s32 tags, s32 block_count, s32 time_stamps, s32 time_stamp_max)
{  SemaParams *param;
  SemaParams sema_param;
  vi_buf->data = data;
  vi_buf->block_count = block_count;
  vi_buf->time_stamps = time_stamps;
  vi_buf->time_stamp_max = time_stamp_max;
  sema_param.init_count = 1;
  vi_buf->tags = (tags & 0xFFFFFFF) | 0x20000000;
  sema_param.max_count = 1;
  param = &sema_param;
  vi_buf->size = block_count << 11;
  vi_buf->sema = create_sema(param);
  ((s32 (*)(void *))vi_buf_reset)(vi_buf);
  vi_buf->total_bytes = 0;
  return 1;
}

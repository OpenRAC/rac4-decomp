/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B3038 (NTSC-U func_003B2E98, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct { s32 data; s32 tags; volatile s32 write_index; volatile s32 count; s32 capacity; } VoBuf;
void disable_interrupts(void);
void enable_interrupts(void);
/* Marks the slot being written in the video output ring as filled and advances to the next one. */
void vo_buf_inc_count(VoBuf *vo_buf) {
    disable_interrupts();
    *(s32 *)(vo_buf->write_index * 0x27E40 + vo_buf->tags) = 2;
    vo_buf->count++;
    vo_buf->write_index = (vo_buf->write_index + 1) % vo_buf->capacity;
    enable_interrupts();
}

/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B30F8 (NTSC-U func_003B2F58, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern s32 vo_buf_is_empty();
typedef struct { s32 data; s32 tags; volatile s32 write_index; volatile s32 count; s32 capacity; } VoBuf;
/* Returns the tag of the oldest filled slot of the video output ring, or 0 when it is empty. */
s32 vo_buf_get_tag(VoBuf *vo_buf) {
 if (vo_buf_is_empty(vo_buf)) return 0; return vo_buf->tags + ((vo_buf->write_index - vo_buf->count + vo_buf->capacity) % vo_buf->capacity) * 0x27E40;
}

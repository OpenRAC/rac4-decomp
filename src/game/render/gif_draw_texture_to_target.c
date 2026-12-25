/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "pal/command_buffer.h"
#include "names/game.h"

void gif_add_textured_rect_strips(PalCommandCursor *p, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s0, s32 s1);

void gif_draw_texture_to_target(PalCommandCursor *p, s32 a1, s32 a2, s32 a3, s32 b, s32 c, s32 d, s32 e, s32 w, s32 h, s32 f, s32 g0, s32 g1, s32 g2, s32 g3, s32 g4, s32 g5, s32 g6, s32 g7) STACK_ARGS;

/* Appends the register writes that limit drawing to a target of the given size and select a
   texture and the target buffer, then a textured rectangle, then a texture flush. */
/* Appends the register writes that make a w by h texture current and restrict drawing to it, a textured
 * quad through `gif_add_textured_rect_strips`, and the writes that end the primitive. */
void gif_draw_texture_to_target(PalCommandCursor *cursor, s32 texture, s32 width, s32 height, s32 pages, s32 log_width, s32 log_height, s32 target,
                   s32 target_width, s32 target_height, s32 target_pages, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0, s32 v0, s32 u1, s32 v1) {
    u64 **pairs = &cursor->pairs;
    *(*pairs)++ = 0x1000000000000004ULL;
    *(*pairs)++ = 0xE;
    *(*pairs)++ = ((u64)(target_width - 1) << 16) | ((u64)(target_height - 1) << 48);
    *(*pairs)++ = 0x41;
    *(*pairs)++ = (texture >> 8) | ((u64)pages << 14) | ((u64)log_width << 26) | ((u64)log_height << 30) | 0x400000000ULL;
    *(*pairs)++ = 7;
    *(*pairs)++ = (target >> 13) | ((u64)target_pages << 16);
    *(*pairs)++ = 0x4D;
    *(*pairs)++ = 0x30802;
    *(*pairs)++ = 0x48;
    *(*pairs)++ = 0x2400000000000001ULL;
    *(*pairs)++ = 1;
    *(*pairs)++ = 0x80808080;
    *(*pairs)++ = 0x316;
    gif_add_textured_rect_strips(cursor, x0, y0, u0, v0, x1, y1, u1, v1, 0);
    *(*pairs)++ = 0x1000000000008001ULL;
    *(*pairs)++ = 0xE;
    *(*pairs)++ = 0;
    *(*pairs)++ = 0x3F;
}

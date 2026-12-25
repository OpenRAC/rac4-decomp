#include "common.h"
#include "vu0.h"
#include "pal/command_buffer.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

typedef struct {
    u8 pad00[0x34];
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 u_fraction;
    f32 v_fraction;
} ScreenCopyRect;

extern ScreenCopyRect D_003360B0;
extern u8 *dma_packet_ptr;
extern s32 D_0021DF5C;
extern s32 D_0021DF60;
extern s32 D_0021DF84;
extern s32 D_0021DF8C;
extern s32 D_0021DF94;
extern s32 D_0021DF9C;
extern void gif_draw_texture_to_target(PalCommandCursor *, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Emit a textured rectangle and advance the command stream by the packet size. */
static inline void emitRectangle(const s32 *texture, const s32 *mode)
{
    PalCommandCursor cursor;
    u8 *start = dma_packet_ptr + 0x10;
    s32 x0 = D_003360B0.x0 << 4;
    s32 y0 = D_003360B0.y0 << 4;
    s32 x1 = D_003360B0.x1 << 4;
    s32 y1 = D_003360B0.y1 << 4;
    s32 u = ((s32)(D_003360B0.u_fraction * 256.0f) << 4) - 8;
    s32 v = ((s32)(D_003360B0.v_fraction * 256.0f) << 4) - 8;
    s32 log_w;
    s32 log_h;
    u32 n;

    cursor.pairs = (u64 *)start;
    *cursor.pairs++ = 0x1000000000000005ULL;
    *cursor.pairs++ = 0xE;
    *cursor.pairs++ = 0;
    *cursor.pairs++ = 0x3F;
    *cursor.pairs++ = 0xA0000000A0ULL;
    *cursor.pairs++ = 0x19;
    *cursor.pairs++ = 0x100000000ULL;
    *cursor.pairs++ = 0x4F;
    *cursor.pairs++ = 0x60;
    *cursor.pairs++ = 0x15;
    *cursor.pairs++ = 5;
    *cursor.pairs++ = 9;
    if (D_0021DF5C & (D_0021DF5C - 1)) {
        log_w = 31 - plzcw_asm(D_0021DF5C);
    } else {
        log_w = 30 - plzcw_asm(D_0021DF5C);
    }
    if (D_0021DF60 & (D_0021DF60 - 1)) {
        log_h = 31 - plzcw_asm(D_0021DF60);
    } else {
        log_h = 30 - plzcw_asm(D_0021DF60);
    }
    gif_draw_texture_to_target(&cursor, *texture, D_0021DF5C, D_0021DF60, D_0021DF5C >> 6,
                  log_w, log_h, *mode, 256, 256, 4, 0x98, 0x98, u + 0xA0, v + 0xA0,
                  x0, y0, x1, y1);
    n = (u32)((u8 *)cursor.pairs - start) >> 4;
    ((u32 *)dma_packet_ptr)[0] = n | 0x10000000;
    ((u32 *)dma_packet_ptr)[1] = 0;
    ((u32 *)dma_packet_ptr)[2] = 0;
    ((u32 *)dma_packet_ptr)[3] = n | 0x50000000;
    dma_packet_ptr += (n << 4) + 0x10;
}

/* Appends a packet that draws the screen-sized texture at D_0021DF9C into the rectangle of
   D_003360B0 inside a 256 by 256 target, with its texture offsets taken from the rectangle
   settings. */
void func_L00_0068FB38(void)
{
    emitRectangle(&D_0021DF9C, &D_0021DF94);
}

/* Appends a packet that draws the screen-sized texture at D_0021DF8C into the rectangle of
   D_003360B0 inside a 256 by 256 target, with its texture offsets taken from the rectangle
   settings. */
void func_L00_00695700__pal(void)
{
    emitRectangle(&D_0021DF8C, &D_0021DF84);
}

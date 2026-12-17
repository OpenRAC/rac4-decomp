/* cflags: -O2 -G8 */
#include "common.h"
#include "vu0.h"
#include "pal/command_buffer.h"

typedef struct {
    u8 pad00[0x34];
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    f32 f44;
    f32 f48;
} Config;

extern Config D_003360B0;
extern u8 *D_00222EE0;
extern s32 D_0021DED4;
extern s32 D_0021DED8;
extern s32 D_0021DF0C;
extern s32 D_0021DF14;
extern void func_004F6AF0(PalCommandCursor *, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Emit a textured rectangle and advance the command stream by the packet size. */
void func_L00_0068C370(void)
{
    PalCommandCursor cursor;
    u8 *start = D_00222EE0 + 0x10;
    s32 x0 = D_003360B0.f34 << 4;
    s32 y0 = D_003360B0.f38 << 4;
    s32 x1 = D_003360B0.f3C << 4;
    s32 y1 = D_003360B0.f40 << 4;
    s32 u = ((s32)(D_003360B0.f44 * 256.0f) << 4) - 8;
    s32 v = ((s32)(D_003360B0.f48 * 256.0f) << 4) - 8;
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
    if (D_0021DED4 & (D_0021DED4 - 1)) {
        log_w = 31 - plzcw_asm(D_0021DED4);
    } else {
        log_w = 30 - plzcw_asm(D_0021DED4);
    }
    if (D_0021DED8 & (D_0021DED8 - 1)) {
        log_h = 31 - plzcw_asm(D_0021DED8);
    } else {
        log_h = 30 - plzcw_asm(D_0021DED8);
    }
    func_004F6AF0(&cursor, D_0021DF14, D_0021DED4, D_0021DED8, D_0021DED4 >> 6,
                  log_w, log_h, D_0021DF0C, 256, 256, 4, 0x98, 0x98, u + 0xA0, v + 0xA0,
                  x0, y0, x1, y1);
    n = (u32)((u8 *)cursor.pairs - start) >> 4;
    ((u32 *)D_00222EE0)[0] = n | 0x10000000;
    ((u32 *)D_00222EE0)[1] = 0;
    ((u32 *)D_00222EE0)[2] = 0;
    ((u32 *)D_00222EE0)[3] = n | 0x50000000;
    D_00222EE0 += (n << 4) + 0x10;
}

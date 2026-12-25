/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00130AA0 (NTSC-U func_00130AA0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    int f0;
    u8 pad4[0x10 - 4];
    int f10;
} FrameBuffer;
typedef struct {
    int f0;
    int pad4;
    int f8;
    int fC;
    int f10;
    u8 pad14[0x140 - 0x14];
} MacroblockState;
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x184 - 0x140];
    int f184;
    u8 pad188[0x1D0 - 0x188];
    FrameBuffer *f1D0;
    u8 pad1D4[0x1E0 - 0x1D4];
    FrameBuffer *f1E0;
    u8 pad1E4[0x1F0 - 0x1E4];
    FrameBuffer *f1F0;
    u8 pad1F4[0x6C8 - 0x1F4];
    MacroblockState blk[1];
    u8 pad808[0x820 - 0x808];
    int f820;
} MpegDecoder;
extern char D_00195208[];
void mpeg_error_format(void *s, char *fmt, int x);
void func_0013C8D8(MpegDecoder *s, int x, int y, int arg2, int arg3, int *mv, int *fs, int a7);
void func_0013F288();

/* Starts reconstruction of one macroblock: for a predicted block sets up the prediction and
   starts the reference fetch, for an intra block only waits for DMA, then records the
   destination and flags. Returns 0 on an invalid motion type. */
int func_0013CFE0(MpegDecoder *decoder, int mb_address, int arg1, int mb_type, int motion_type, int *motion_vectors, int *fs, int a7)
{
    int var1;
    int mb_x;
    int mb_y;
    FrameBuffer *p;
    int px;
    int py;

    var1 = mb_type & 1;
    mb_y = mb_address / decoder->f13C;
    mb_x = mb_address % decoder->f13C;
    px = mb_x << 4;
    py = mb_y << 4;
    if (var1) {
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        decoder->blk[decoder->f820].f10 = 0;
    } else {
        if ((u32)(motion_type - 1) >= 3) {
            mpeg_error_format(decoder, D_00195208, motion_type);
            decoder->f12C = 1;
            return 0;
        }
        func_0013C8D8(decoder, px, py, mb_type, motion_type, motion_vectors, fs, a7);
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        func_0013F288(decoder);
        decoder->blk[decoder->f820].f10 = 1;
    }
    if (arg1 == 1 && (mb_type & 2)) {
        decoder->blk[decoder->f820].fC = arg1;
    } else {
        decoder->blk[decoder->f820].fC = 0;
    }
    decoder->blk[decoder->f820].f8 = var1;
    if (decoder->f184 == 3) {
        decoder->blk[decoder->f820].f0 = decoder->f1D0->f0 + (mb_x * decoder->f1D0->f10 + mb_y) * 0x180;
    } else {
        if (decoder->f184 == 2) {
            p = decoder->f1F0;
        } else {
            p = decoder->f1E0;
        }
        decoder->blk[decoder->f820].f0 = p->f0 + (mb_x * p->f10 + mb_y) * 0x180;
    }
    return 1;
}

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00130AA0 (NTSC-U func_00130AA0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    int data;
    u8 pad4[0x10 - 4];
    int mb_height;
} FrameBuffer;
typedef struct {
    int destination;
    int pad4;
    int intra;
    int fC;
    int predicted;
    u8 pad14[0x140 - 0x14];
} MacroblockState;
typedef struct {
    u8 pad0[0x12C];
    int error;
    u8 pad130[0x13C - 0x130];
    int mb_width;
    u8 pad140[0x184 - 0x140];
    int picture_structure;
    u8 pad188[0x1D0 - 0x188];
    FrameBuffer *current_frame;
    u8 pad1D4[0x1E0 - 0x1D4];
    FrameBuffer *current_top;
    u8 pad1E4[0x1F0 - 0x1E4];
    FrameBuffer *current_bottom;
    u8 pad1F4[0x6C8 - 0x1F4];
    MacroblockState blk[1];
    u8 pad808[0x820 - 0x808];
    int current_buffer;
} MpegDecoder;
extern char str_invalid_modion_type_ignored[];
void mpeg_error_format(void *s, char *fmt, int x);
void mpeg_get_all_refs(MpegDecoder *s, int x, int y, int arg2, int arg3, int *mv, int *fs, int a7);
void mpeg_start_reference_fetch();

/* Starts reconstruction of one macroblock: for a predicted block sets up the prediction and
   starts the reference fetch, for an intra block only waits for DMA, then records the
   destination and flags. Returns 0 on an invalid motion type. */
int mpeg_motion_comp_start(MpegDecoder *decoder, int mb_address, int arg1, int mb_type, int motion_type, int *motion_vectors, int *fs, int a7)
{
    int var1;
    int mb_x;
    int mb_y;
    FrameBuffer *p;
    int px;
    int py;

    var1 = mb_type & 1;
    mb_y = mb_address / decoder->mb_width;
    mb_x = mb_address % decoder->mb_width;
    px = mb_x << 4;
    py = mb_y << 4;
    if (var1) {
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        decoder->blk[decoder->current_buffer].predicted = 0;
    } else {
        if ((u32)(motion_type - 1) >= 3) {
            mpeg_error_format(decoder, str_invalid_modion_type_ignored, motion_type);
            decoder->error = 1;
            return 0;
        }
        mpeg_get_all_refs(decoder, px, py, mb_type, motion_type, motion_vectors, fs, a7);
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        mpeg_start_reference_fetch(decoder);
        decoder->blk[decoder->current_buffer].predicted = 1;
    }
    if (arg1 == 1 && (mb_type & 2)) {
        decoder->blk[decoder->current_buffer].fC = arg1;
    } else {
        decoder->blk[decoder->current_buffer].fC = 0;
    }
    decoder->blk[decoder->current_buffer].intra = var1;
    if (decoder->picture_structure == 3) {
        decoder->blk[decoder->current_buffer].destination = decoder->current_frame->data + (mb_x * decoder->current_frame->mb_height + mb_y) * 0x180;
    } else {
        if (decoder->picture_structure == 2) {
            p = decoder->current_bottom;
        } else {
            p = decoder->current_top;
        }
        decoder->blk[decoder->current_buffer].destination = p->data + (mb_x * p->mb_height + mb_y) * 0x180;
    }
    return 1;
}

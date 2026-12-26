/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00134C08 (NTSC-U func_00134C08, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x160];
    s32 coding_type;
    u8 pad164[0x838 - 0x164];
    long input_pts;
    long input_dts;
    u8 pad848[0x868 - 0x848];
    s32 mpeg;
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;
} MpegDecoder;

typedef struct {
    s32 type;
    s32 pad4;
    long pts;
    long dts;
} MpegEvent;

extern void mpeg_byte_align();
extern void mpeg_header_skip_bits();
extern s32 mpeg_peek_bits();
extern u32 mpeg_get_bits();
extern void mpeg_sequence_header();
extern void mpeg_group_of_pictures_header();
extern void mpeg_picture_header();
extern s32 mpeg_dispatch_callback(s32, s32 *);

/* Reads start codes and headers until a picture header, then reports its time stamps through the
   callback. Returns the picture type, 0 at end of sequence or -1 if aborted. */
s32 mpeg_read_headers_until_picture(MpegDecoder *decoder)
{
    MpegEvent event;

    for (;;) {
        if (decoder->aborted != 0) {
            return -1;
        }
        mpeg_byte_align(decoder);
        while (mpeg_peek_bits(decoder, 0x18) != 1 && decoder->aborted == 0) {
            mpeg_header_skip_bits(decoder, 8);
        }
        switch (mpeg_get_bits(decoder, 0x20)) {
        case 0x1B3:
            mpeg_sequence_header(decoder);
            break;
        case 0x1B7:
            return 0;
        case 0x1B8:
            mpeg_group_of_pictures_header(decoder);
            break;
        case 0x100:
            mpeg_picture_header(decoder);
            event.type = 5;
            event.pts = -1;
            event.dts = -1;
            mpeg_dispatch_callback(decoder->mpeg, (s32 *)&event);
            decoder->input_pts = event.pts;
            decoder->input_dts = event.dts;
            return decoder->coding_type;
        }
    }
}

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00134C08 (NTSC-U func_00134C08, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} MpegDecoder;

typedef struct {
    s32 f0;
    s32 pad4;
    long f8;
    long f10;
} MpegEvent;

extern void func_001412A8();
extern void func_00141140();
extern s32 func_0013EEB0();
extern u32 mpeg_get_bits();
extern void mpeg_sequence_header();
extern void mpeg_group_of_pictures_header();
extern void mpeg_picture_header();
extern s32 func_00142290(s32, s32 *);

/* Reads start codes and headers until a picture header, then reports its time stamps through the
   callback. Returns the picture type, 0 at end of sequence or -1 if aborted. */
s32 mpeg_read_headers_until_picture(MpegDecoder *decoder)
{
    MpegEvent event;

    for (;;) {
        if (decoder->f878 != 0) {
            return -1;
        }
        func_001412A8(decoder);
        while (func_0013EEB0(decoder, 0x18) != 1 && decoder->f878 == 0) {
            func_00141140(decoder, 8);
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
            event.f0 = 5;
            event.f8 = -1;
            event.f10 = -1;
            func_00142290(decoder->f868, (s32 *)&event);
            decoder->f838 = event.f8;
            decoder->f840 = event.f10;
            return decoder->f160;
        }
    }
}

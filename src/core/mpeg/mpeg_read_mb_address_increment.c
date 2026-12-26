/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00132428 (NTSC-U func_00132428, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* libmpeg: macroblock_address_increment through IPU VDEC; 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x12C];
    s32 error;           /* 0x12C */
    u8 pad130[0x828 - 0x130];
    s32 refill_needed;  /* 0x828 */
    s32 last_command;   /* 0x82C */
    u8 pad830[0x848 - 0x830];
    s32 next_bits;      /* 0x848 */
    s32 bits_valid;     /* 0x84C */
    u8 pad850[0x858 - 0x850];
    s32 is_mpeg2;           /* 0x858 */
} MpegDecoder;

extern void mpeg_bits_wait_ipu(MpegDecoder *);
extern long mpeg_ipu_wait_result(MpegDecoder *);
extern s32 mpeg_peek_bits(MpegDecoder *, s32);
extern void mpeg_macroblock_skip_bits(MpegDecoder *, s32);
extern void mpeg_error_format(MpegDecoder *, char *, s32);
extern char str_invalid_macroblock_address_increment_code_0x[];

/* Reads a macroblock address increment with the IPU, adding 33 for each escape code and skipping
   MPEG-1 stuffing. Returns 1 and sets the error flag on a bad code. */
s32 mpeg_read_mb_address_increment(MpegDecoder *decoder) {
    s32 increment = 0;
    s32 again;

    do {
        long r;
        u32 var3;
        s32 c;
        mpeg_bits_wait_ipu(decoder);
        {
            u32 cmd = 0x30000000;
            *(volatile u32 *)0x10002000 = cmd;
            decoder->last_command = cmd;
            decoder->refill_needed = 0;
        }
        r = mpeg_ipu_wait_result(decoder);
        {
            s32 bp = *(volatile s32 *)0x10002020;
            long top = *(volatile long *)0x10002030;
            decoder->next_bits = top;
            if (top < 0) {
                decoder->bits_valid = (0x20 - (bp & 0x1F)) & 0x1F;
            } else {
                decoder->bits_valid = 0x20;
            }
        }
        decoder->error = (s32)r == 0;
        var3 = (s16)r;
        switch (var3) {
        case 0x22:
            again = 1;
            break;
        case 0x23:
            again = 1;
            increment += 0x21;
            break;
        case 0:
            c = mpeg_peek_bits(decoder, 0xB);
            if (decoder->is_mpeg2 != 0 && c == 0xF) {
                mpeg_macroblock_skip_bits(decoder, 0xB);
                again = 1;
                break;
            }
            mpeg_error_format(decoder, str_invalid_macroblock_address_increment_code_0x, var3);
            decoder->error = 1;
            return 1;
        default:
            increment += var3;
            again = 0;
            break;
        }
    } while (again);
    return increment;
}

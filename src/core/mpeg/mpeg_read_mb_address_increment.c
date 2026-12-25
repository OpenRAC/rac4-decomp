/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00132428 (NTSC-U func_00132428, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* libmpeg: macroblock_address_increment through IPU VDEC; 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;           /* 0x12C */
    u8 pad130[0x828 - 0x130];
    s32 x828;           /* 0x828 */
    s32 x82C;           /* 0x82C */
    u8 pad830[0x848 - 0x830];
    s32 x848;           /* 0x848 */
    s32 x84C;           /* 0x84C */
    u8 pad850[0x858 - 0x850];
    s32 x858;           /* 0x858 */
} MpegDecoder;

extern void func_0013EFD8(MpegDecoder *);
extern long mpeg_ipu_wait_result(MpegDecoder *);
extern s32 func_0013EEB0(MpegDecoder *, s32);
extern void func_0013F010(MpegDecoder *, s32);
extern void mpeg_error_format(MpegDecoder *, char *, s32);
extern char D_001952D8[];

/* Reads a macroblock address increment with the IPU, adding 33 for each escape code and skipping
   MPEG-1 stuffing. Returns 1 and sets the error flag on a bad code. */
s32 mpeg_read_mb_address_increment(MpegDecoder *decoder) {
    s32 increment = 0;
    s32 again;

    do {
        long r;
        u32 var3;
        s32 c;
        func_0013EFD8(decoder);
        {
            u32 cmd = 0x30000000;
            *(volatile u32 *)0x10002000 = cmd;
            decoder->x82C = cmd;
            decoder->x828 = 0;
        }
        r = mpeg_ipu_wait_result(decoder);
        {
            s32 bp = *(volatile s32 *)0x10002020;
            long top = *(volatile long *)0x10002030;
            decoder->x848 = top;
            if (top < 0) {
                decoder->x84C = (0x20 - (bp & 0x1F)) & 0x1F;
            } else {
                decoder->x84C = 0x20;
            }
        }
        decoder->x12C = (s32)r == 0;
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
            c = func_0013EEB0(decoder, 0xB);
            if (decoder->x858 != 0 && c == 0xF) {
                func_0013F010(decoder, 0xB);
                again = 1;
                break;
            }
            mpeg_error_format(decoder, D_001952D8, var3);
            decoder->x12C = 1;
            return 1;
        default:
            increment += var3;
            again = 0;
            break;
        }
    } while (again);
    return increment;
}

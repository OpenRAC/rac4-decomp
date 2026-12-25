/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00133C58 (NTSC-U func_00133C58, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    u8 pad1C8[0x878 - 0x1C8];
    int f878;
} MpegDecoder;
void func_001412A8(void *s);
void func_001412A0(void *s);
int func_0013EEB0(void *s, int n);
int mpeg_get_bits(void *s, int n);
void func_00141140(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
extern s32 mpeg_error();
extern char D_00195310[];
extern char D_00195338[];

/* Finds the next slice start code, reads the quantiser scale and first address increment, and
   resets the motion predictors. Returns 0 on success, 1 on a bad increment and 2 if the start
   code is not a slice. */
int mpeg_read_slice_header(MpegDecoder *decoder, int a1, int *mb_address, int *mb_increment, int *predictors)
{
    int start_code;
    int v;

    decoder->f12C = 0;
    func_001412A8(decoder);
    while (func_0013EEB0(decoder, 0x18) != 1 && decoder->f878 == 0) {
        func_00141140(decoder, 8);
    }
    start_code = func_0013EEB0(decoder, 0x20);
    if ((u32)(start_code - 0x101) >= 0xAF) {
        mpeg_error_format(decoder, D_00195310, start_code);
        return 2;
    }
    func_001412A0(decoder);
    decoder->f1C4 = mpeg_get_bits(decoder, 5);
    if (mpeg_get_bits(decoder, 1)) {
        mpeg_get_bits(decoder, 1);
        func_00141140(decoder, 7);
        while (mpeg_get_bits(decoder, 1)) {
            func_00141140(decoder, 8);
        }
    }
    v = mpeg_read_mb_address_increment(decoder);
    *mb_increment = v;
    if (decoder->f12C) {
        mpeg_error(decoder, D_00195338);
        return 1;
    }
    *mb_address = ((start_code & 0xFF) - 1) * decoder->f13C + v - 1;
    *mb_increment = 1;
    decoder->f1C0 = 1;
    predictors[5] = 0;
    predictors[4] = 0;
    predictors[1] = 0;
    predictors[0] = 0;
    predictors[7] = 0;
    predictors[6] = 0;
    predictors[3] = 0;
    predictors[2] = 0;
    return 0;
}

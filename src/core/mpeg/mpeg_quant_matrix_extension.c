/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001346E8 (NTSC-U func_001346E8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* libmpeg: sequence extension flags (two IPU setup commands, two checks); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x828];
    s32 x828;           /* 0x828 */
    u32 x82C;           /* 0x82C */
    u8 pad830[0x850 - 0x830];
    u32 x850;           /* 0x850 */
    u32 x854;           /* 0x854 */
} MpegDecoder;

extern u32 mpeg_get_bits();
extern void func_00141108(MpegDecoder *);
extern s32 mpeg_error();
extern char D_001953C0[];
extern char D_001953E8[];

static __inline__ void var1(MpegDecoder *p, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    p->x82C = cmd & 0xF0000000;
    if (p->x82C == 0x20000000 || p->x82C == 0x30000000 || p->x82C == 0x40000000) {
        p->x828 = 0;
    } else {
        p->x828 = 1;
    }
}

/* Reads a quantiser matrix extension, loading the intra and non-intra matrices into the IPU when
   present and reporting an error for chroma matrices. */
void mpeg_quant_matrix_extension(MpegDecoder *decoder) {
    if ((decoder->x850 = mpeg_get_bits(decoder, 1)) != 0) {
        func_00141108(decoder);
        var1(decoder, 0x50000000);
        func_00141108(decoder);
    }
    if ((decoder->x854 = mpeg_get_bits(decoder, 1)) != 0) {
        func_00141108(decoder);
        var1(decoder, 0x58000000);
        func_00141108(decoder);
    }
    if (mpeg_get_bits(decoder, 1) != 0) {
        mpeg_error(decoder, D_001953C0);
    }
    if (mpeg_get_bits(decoder, 1) != 0) {
        mpeg_error(decoder, D_001953E8);
    }
}

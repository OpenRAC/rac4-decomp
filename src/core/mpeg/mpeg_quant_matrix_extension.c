/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001346E8 (NTSC-U func_001346E8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* libmpeg: sequence extension flags (two IPU setup commands, two checks); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x828];
    s32 refill_needed;  /* 0x828 */
    u32 last_command;   /* 0x82C */
    u8 pad830[0x850 - 0x830];
    u32 load_intra_matrix;     /* 0x850 */
    u32 load_non_intra_matrix; /* 0x854 */
} MpegDecoder;

extern u32 mpeg_get_bits();
extern void mpeg_header_wait_ipu(MpegDecoder *);
extern s32 mpeg_error();
extern char str_load_chroma_intra_quantizer_matrix_1[];
extern char str_load_chroma_non_intra_quantizer_matrix[];

static __inline__ void var1(MpegDecoder *p, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    p->last_command = cmd & 0xF0000000;
    if (p->last_command == 0x20000000 || p->last_command == 0x30000000 || p->last_command == 0x40000000) {
        p->refill_needed = 0;
    } else {
        p->refill_needed = 1;
    }
}

/* Reads a quantiser matrix extension, loading the intra and non-intra matrices into the IPU when
   present and reporting an error for chroma matrices. */
void mpeg_quant_matrix_extension(MpegDecoder *decoder) {
    if ((decoder->load_intra_matrix = mpeg_get_bits(decoder, 1)) != 0) {
        mpeg_header_wait_ipu(decoder);
        var1(decoder, 0x50000000);
        mpeg_header_wait_ipu(decoder);
    }
    if ((decoder->load_non_intra_matrix = mpeg_get_bits(decoder, 1)) != 0) {
        mpeg_header_wait_ipu(decoder);
        var1(decoder, 0x58000000);
        mpeg_header_wait_ipu(decoder);
    }
    if (mpeg_get_bits(decoder, 1) != 0) {
        mpeg_error(decoder, str_load_chroma_intra_quantizer_matrix_1);
    }
    if (mpeg_get_bits(decoder, 1) != 0) {
        mpeg_error(decoder, str_load_chroma_non_intra_quantizer_matrix);
    }
}

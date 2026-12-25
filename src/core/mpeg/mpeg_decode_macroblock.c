/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00131ED0 (NTSC-U func_00131ED0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 f0;
    u8 pad4[0x138 - 4];
    s32 f138;
    u8 pad13C[0x140 - 0x13C];
} MacroblockState;

typedef struct {
    u8 pad0[0x12C];
    s32 f12C;
    u8 pad130[0x160 - 0x130];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 f184;
    s32 f188;
    s32 f18C;
    s32 f190;
    u8 pad194[0x1C0 - 0x194];
    s32 f1C0;
    s32 f1C4;
    u8 pad1C8[0x5A4 - 0x1C8];
    MacroblockState blk[1];
    u8 pad6E4[0x820 - 0x6E4];
    s32 f820;
    s32 f824;
    s32 f828;
    s32 f82C;
    u8 pad830[0x848 - 0x830];
    s32 f848;
    s32 f84C;
    u8 pad850[0x858 - 0x850];
    s32 f858;
} MpegDecoder;

extern void func_0013EFD8();
extern long mpeg_ipu_wait_result();
extern s32 mpeg_error();
extern s32 mpeg_get_bits();
extern void mpeg_read_motion_vectors();
extern void mpeg_decode_motion_vector();
extern void func_0013F010();
extern void mpeg_start_ipu_output_dma();
extern char D_001952B8[];

static __inline__ void var1(MpegDecoder *p, u32 cmd)
{
    u32 m;

    *(volatile u32 *)0x10002000 = cmd;
    m = cmd & 0xF0000000;
    p->f82C = m;
    if (m == 0x20000000 || m == 0x30000000 || m == 0x40000000) {
        p->f828 = 0;
    } else {
        p->f828 = 1;
    }
}

/* Reads one macroblock header through the IPU (type, motion type, DCT type, quantiser scale and
   motion vectors), resets predictors as required and issues the block decode command. Returns 0
   on a stream error. */
s32 mpeg_decode_macroblock(MpegDecoder *decoder, s32 *mb_type, s32 *motion_type, s32 *dct_type, s32 *motion_vectors, s32 *field_selects, s32 dmvector)
{
    long r;
    u32 bp;
    long top;
    s32 s;
    s32 fwd;
    s32 bwd;
    s32 var2;
    s32 var3;
    s32 v;

    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xF8FFFFFF) | (decoder->f160 << 24);
    func_0013EFD8(decoder);
    var1(decoder, 0x34000000);
    r = mpeg_ipu_wait_result(decoder);
    bp = *(volatile u32 *)0x10002020;
    top = *(volatile long *)0x10002030;
    decoder->f848 = top;
    if (top < 0) {
        decoder->f84C = -(bp & 0x1F) & 0x1F;
    } else {
        decoder->f84C = 0x20;
    }
    decoder->f12C = (s32)r == 0;
    s = (s16)r;
    *mb_type = s;
    if (s == 0) {
        mpeg_error(decoder, D_001952B8);
        decoder->f12C = 1;
        return 0;
    }
    if (s & 0xC) {
        if (decoder->f184 == 3 && decoder->f18C != 0) {
            *motion_type = 2;
        } else {
            *motion_type = mpeg_get_bits(decoder, 2);
        }
    } else if (s & 1) {
        if (decoder->f190 != 0) {
            *motion_type = (decoder->f184 == 3) ? 2 : 1;
        }
    }
    if (decoder->f184 == 3) {
        fwd = (*motion_type == 1) ? 2 : 1;
        bwd = (*motion_type == 2);
    } else {
        fwd = (*motion_type == 2) ? 2 : 1;
        bwd = 0;
    }
    var2 = (*motion_type == 3);
    var3 = 0;
    if (!bwd) {
        var3 = (decoder->f184 == 3);
    }
    *dct_type = (decoder->f184 == 3 && decoder->f18C == 0 && (*mb_type & 3)) ? mpeg_get_bits(decoder, 1) : 0;
    if (*mb_type & 0x10) {
        decoder->f1C4 = mpeg_get_bits(decoder, 5);
    }
    if ((*mb_type & 8) || ((*mb_type & 1) && decoder->f190 != 0)) {
        if (decoder->f858 != 0) {
            mpeg_read_motion_vectors(decoder, motion_vectors, dmvector, field_selects, 0, fwd, bwd, decoder->f174 - 1, decoder->f178 - 1, var2, var3);
        } else {
            mpeg_decode_motion_vector(decoder, motion_vectors, dmvector, decoder->f168 - 1, decoder->f168 - 1, 0, 0, decoder->f164);
        }
    }
    if (decoder->f12C != 0) {
        return 0;
    }
    if (*mb_type & 4) {
        if (decoder->f858 != 0) {
            mpeg_read_motion_vectors(decoder, motion_vectors, dmvector, field_selects, 1, fwd, bwd, decoder->f17C - 1, decoder->f180 - 1, 0, var3);
        } else {
            mpeg_decode_motion_vector(decoder, motion_vectors + 2, dmvector, decoder->f170 - 1, decoder->f170 - 1, 0, 0, decoder->f16C);
        }
    }
    if (decoder->f12C != 0) {
        return 0;
    }
    if ((*mb_type & 1) && decoder->f190 != 0) {
        func_0013F010(decoder, 1);
    }
    if (*mb_type & 3) {
        mpeg_start_ipu_output_dma(decoder->blk[decoder->f820].f0, 0x300);
        func_0013EFD8(decoder);
        var1(decoder, ((*mb_type & 1) << 27) | (((*dct_type << 25) | (decoder->f1C0 << 26)) | ((decoder->f1C4 << 16) | 0x20000000)));
    } else {
        decoder->blk[decoder->f820].f138 = 1;
    }
    decoder->f1C0 = 0;
    if (decoder->f12C != 0) {
        return 0;
    }
    if (!(*mb_type & 1)) {
        decoder->f1C0 = 1;
    }
    if ((*mb_type & 1) && decoder->f190 == 0) {
        motion_vectors[5] = 0;
        motion_vectors[4] = 0;
        motion_vectors[1] = 0;
        motion_vectors[0] = 0;
        motion_vectors[7] = 0;
        motion_vectors[6] = 0;
        motion_vectors[3] = 0;
        motion_vectors[2] = 0;
    }
    if (decoder->f160 == 2 && !(*mb_type & 9)) {
        motion_vectors[5] = 0;
        motion_vectors[4] = 0;
        motion_vectors[1] = 0;
        motion_vectors[0] = 0;
        if (decoder->f184 == 3) {
            *motion_type = 2;
        } else {
            *motion_type = 1;
            *field_selects = (decoder->f184 == 2);
        }
    }
    return 1;
}

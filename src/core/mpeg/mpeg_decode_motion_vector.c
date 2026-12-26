/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00131908 (NTSC-U func_00131908, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x12C];
    s32 error;
    u8 pad1[0x828 - 0x130];
    s32 refill_needed;
    u32 last_command;
    u8 pad2[0x848 - 0x830];
    s32 next_bits;
    s32 bits_valid;
} MpegDecoder;

extern void mpeg_bits_wait_ipu(MpegDecoder *);
extern u64 mpeg_ipu_wait_result(MpegDecoder *);
extern s32 mpeg_get_bits(MpegDecoder *, s32);

#define M1 ((volatile u32 *)0x10002000)
#define M2  ((volatile u32 *)0x10002020)
#define M3 ((volatile s64 *)0x10002030)

static __inline__ void var1(MpegDecoder *p, u32 cmd) {
    *M1 = cmd;
    p->last_command = cmd & 0xF0000000;
    if (p->last_command == 0x20000000 || p->last_command == 0x30000000 || p->last_command == 0x40000000) {
        p->refill_needed = 0;
    } else {
        p->refill_needed = 1;
    }
}

static __inline__ s16 var2(MpegDecoder *p, u32 cmd) {
    u64 r;
    u32 bp;
    s64 top;
    var1(p, cmd);
    r = mpeg_ipu_wait_result(p);
    bp = *M2;
    top = *M3;
    p->next_bits = top;
    if (top < 0) {
        p->bits_valid = -(bp & 0x1F) & 0x1F;
    } else {
        p->bits_valid = 32;
    }
    p->error = (s32)r == 0;
    return r;
}

static __inline__ s16 var3(MpegDecoder *p, s32 tbl) {
    return var2(p, 0x30000000 | (tbl << 26));
}

static __inline__ void var4(s32 *var5, s32 var6, s32 var7, s32 var8, s32 arg5) {
    s32 lim, vec;
    lim = 16 << var6;
    vec = arg5 ? (*var5 >> 1) : (*var5);
    if (var7 > 0) {
        vec += ((var7 - 1) << var6) + var8 + 1;
        if (vec >= lim) vec -= lim + lim;
    } else if (var7 < 0) {
        vec -= ((-var7 - 1) << var6) + var8 + 1;
        if (vec < -lim) vec += lim + lim;
    }
    *var5 = arg5 ? (vec << 1) : vec;
}

/* Reads one motion vector (both components, with optional dual-prime differentials) from the IPU
   and adds it to the predictor, wrapping to the f_code range. */
void mpeg_decode_motion_vector(MpegDecoder *decoder, s32 *predictor, s32 *dmvector, s32 x_r_size, s32 y_r_size, s32 dmv, s32 halve_vertical, s32 full_pel) {
    s32 motion_code, residual;

    mpeg_bits_wait_ipu(decoder);
    motion_code = var3(decoder, 2);
    residual = (x_r_size != 0 && motion_code != 0) ? mpeg_get_bits(decoder, x_r_size) : 0;
    var4(&predictor[0], x_r_size, motion_code, residual, full_pel);
    if (dmv) {
        mpeg_bits_wait_ipu(decoder);
        dmvector[0] = var3(decoder, 3);
    }
    mpeg_bits_wait_ipu(decoder);
    motion_code = var3(decoder, 2);
    residual = (y_r_size != 0 && motion_code != 0) ? mpeg_get_bits(decoder, y_r_size) : 0;
    if (halve_vertical) predictor[1] >>= 1;
    var4(&predictor[1], y_r_size, motion_code, residual, full_pel);
    if (halve_vertical) predictor[1] <<= 1;
    if (dmv) {
        mpeg_bits_wait_ipu(decoder);
        dmvector[1] = var3(decoder, 3);
    }
}

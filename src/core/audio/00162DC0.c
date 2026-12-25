/* cflags: -G16 */
#include "common.h"
#include "names/core.h"

/* NTSC-U port of the matched PAL routine in src/pal/core/audio/00163308.c,
 * OpenRAC main at 3181de05afb49aabc7a3d5777d76111f76c09b3c. */

s32 D_0021E0D8[3] = {0};
extern u8 D_0021DC18[];
extern u8 D_0021DC20[3];

typedef struct { u8 bytes[8]; } Block;

typedef struct {
    void *f0;
    u16 f4;
    u8 f6[2];
    u8 *f8;
    u8 fC[2];
    u16 fE;
    u8 f10[8];
} Type1;

typedef struct {
    u8 f0[4];
    void *f4;
    void *f8;
    void *fC;
    u8 f10[0x18];
    Type1 f28[3];
} Type2;

extern s32 D_0021E054;
/* The two trailing slot words are also accessed by their own addresses. */
extern s32 D_0021E0DC;
extern s32 D_0021E0E0;
extern u8 D_0021BB90[3][0x800];
extern u8 D_0021BA50[0x140];
extern char D_001A4F40[];
extern char D_001A4F70[];
extern char D_001A4F90[];
extern char D_001A4FE8[];
extern char D_001A5018[];
extern s32 func_00162D60(void);
extern s32 libc_printf(const char *, ...);
extern void *libc_memset(void *, s32, u32);
extern void *func_0011A41C(void *, const void *, u32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 func_0011A2DC(const void *, const void *, u32);
extern s32 func_00147C30(void *, void *, void *);
extern s32 voice_decode_mix(void *, void *, void *, const void *, const void *, const void *);
extern s32 voice_get_synth_byte(void *, u8 *);
extern void func_00147CD8(void *, void *, void *);

/* Drain queued blocks from three slots and copy decoded samples to output. */
s32 func_00162DC0(Type2 *context, u8 *output)
{
    s32 length = 0;
    s32 i;
    u8 done;

    if (!func_00162D60()) {
        libc_printf(D_001A4F40, D_0021E054);
        return 0;
    }
    for (i = 0; i < 3; i++) {
        u8 pending = D_0021DC18[i];

        if (pending >= 4 || D_0021E0D8[i] == 1) {
            if (pending == 0) {
                libc_memset(context->f28[i].f8, 0, 8);
            } else {
                D_0021E0D8[i] = 1;
                *(u8 *)((u32)i + (u32)D_0021DC20) = 4;
                *(Block *)context->f28[i].f8 = *(Block *)D_0021BB90[i];
                --D_0021DC18[i];
                func_0011A41C(D_0021BB90[i], D_0021BB90[i] + 8, 0x7F8);
            }
        } else {
            libc_memset(context->f28[i].f8, 0, 8);
        }
    }
    if (D_0021E0D8[0] == 0 && D_0021E0DC == 0 && D_0021E0E0 == 0) {
        return 0;
    }
    func_00147C30(context->f4, context->f8, context->fC);
    context->f28[0].fE = 0;
    context->f28[1].fE = 0;
    context->f28[2].fE = 0;
    do {
        s32 result = voice_decode_mix(context->f4, context->f8, context->fC,
                                   &context->f28[0], &context->f28[1], &context->f28[2]);
        if (result != 0) {
            libc_printf(D_001A4F70, D_0021E054, result);
            return 0;
        }
        if (context->f28[0].f4 != 0) {
            libc_memset(D_0021BA50, 0, 0x140);
            if (func_0011A2DC(context->f28[0].f0, D_0021BA50, 0x140) == 0) {
                libc_printf(D_001A4F90, D_0021E054, D_0021DC18[0]);
            }
            libc_memcpy(output + length, context->f28[0].f0, context->f28[0].f4 * 2);
            length += context->f28[0].f4 * 2;
        } else {
            libc_printf(D_001A4FE8, D_0021E054);
        }
        voice_get_synth_byte(context->f4, &done);
    } while (done == 0);
    func_00147CD8(context->f4, context->f8, context->fC);
    if (length == 0) {
        libc_printf(D_001A5018, D_0021E054);
    }
    return length;
}


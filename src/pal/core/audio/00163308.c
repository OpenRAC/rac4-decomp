/* cflags: -G16 */
#include "common.h"
#include "names/pal/core.h"

s32 D_0021E160[3] = {0};
extern u8 D_0021DC98[];
extern u8 D_0021DCA0[3];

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

extern s32 D_0021E0DC;
/* The two trailing slot words are also accessed by their own addresses. */
extern s32 D_0021E164;
extern s32 D_0021E168;
extern u8 D_0021BC10[3][0x800];
extern u8 D_0021BAD0[0x140];
extern char D_001A4FC0[];
extern char D_001A4FF0[];
extern char D_001A5010[];
extern char D_001A5068[];
extern char D_001A5098[];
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
s32 func_00162DC8(Type2 *context, u8 *output)
{
    s32 length = 0;
    s32 i;
    u8 done;

    if (!func_00162D60()) {
        libc_printf(D_001A4FC0, D_0021E0DC);
        return 0;
    }
    for (i = 0; i < 3; i++) {
        u8 pending = D_0021DC98[i];

        if (pending >= 4 || D_0021E160[i] == 1) {
            if (pending == 0) {
                libc_memset(context->f28[i].f8, 0, 8);
            } else {
                D_0021E160[i] = 1;
                *(u8 *)((u32)i + (u32)D_0021DCA0) = 4;
                *(Block *)context->f28[i].f8 = *(Block *)D_0021BC10[i];
                --D_0021DC98[i];
                func_0011A41C(D_0021BC10[i], D_0021BC10[i] + 8, 0x7F8);
            }
        } else {
            libc_memset(context->f28[i].f8, 0, 8);
        }
    }
    if (D_0021E160[0] == 0 && D_0021E164 == 0 && D_0021E168 == 0) {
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
            libc_printf(D_001A4FF0, D_0021E0DC, result);
            return 0;
        }
        if (context->f28[0].f4 != 0) {
            libc_memset(D_0021BAD0, 0, 0x140);
            if (func_0011A2DC(context->f28[0].f0, D_0021BAD0, 0x140) == 0) {
                libc_printf(D_001A5010, D_0021E0DC, D_0021DC98[0]);
            }
            libc_memcpy(output + length, context->f28[0].f0, context->f28[0].f4 * 2);
            length += context->f28[0].f4 * 2;
        } else {
            libc_printf(D_001A5068, D_0021E0DC);
        }
        voice_get_synth_byte(context->f4, &done);
    } while (done == 0);
    func_00147CD8(context->f4, context->f8, context->fC);
    if (length == 0) {
        libc_printf(D_001A5098, D_0021E0DC);
    }
    return length;
}

/* A slot is available when it is unblocked and any active cooldown has expired. */
s32 func_00163298(s32 slot)
{
    if (D_0021E160[slot] == 1) {
        if (D_0021DC98[slot] == 0 && D_0021DCA0[slot] == 0) {
            return 1;
        }
        return 0;
    }
    if (D_0021DC98[slot] == 0) {
        return 1;
    }
    return 0;
}

/* Clear expired slots and decrement the cooldown for unblocked slots. */
void func_00163308(void)
{
    u8 *blocked = D_0021DC98;
    s32 slot;
    for (slot = 0; slot < 3; slot++) {
        if (D_0021E160[slot] == 1 && *(u8 *)((u32)slot + (u32)blocked) == 0) {
            if (D_0021DCA0[slot] == 0) {
                D_0021E160[slot] = 0;
            } else {
                D_0021DCA0[slot]--;
            }
        }
    }
}

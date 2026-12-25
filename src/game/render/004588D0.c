/* cflags: -fno-sched-spec */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

#define F(p, T, o) (*(T *)((u8 *)(p) + (o)))

/* Display state: GS display and drawing registers (reached by offset), then the screen setup. */
typedef struct {
    u8 pad0[0x150];
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    s16 f15C;
    s16 f15E;
    u8 pad160[4];
    s16 f164;
    u8 pad166[2];
    s16 f168;
    s16 f16A;
    s16 f16C;
    s16 f16E;
    s32 f170;
} DisplayState;

extern DisplayState display_settings;
extern DisplayState *D_0021DA7C;
extern s32 progressive_scan;
extern s32 D_001DFCF0[];
extern s32 D_0021DAA8;
extern s32 D_0021DAAC;
extern s32 D_0021DAB0;
extern s32 D_0021DAB4;
extern s32 D_0021DAB8;
extern s32 D_0021DABC;
extern s32 D_0021DAC0;
extern s32 D_0021DAC4;
extern s32 D_0021DAC8;
extern s32 D_0021DACC;
extern s32 D_0021DAD0;
extern s32 D_0021DAD4;
extern u64 D_0020BF10[];
extern u64 D_0020BCB0[];
extern u64 D_0020C3F0[];
extern u64 D_0020C540[];
extern u64 D_00171200[];
extern u64 D_00171340[];
extern u64 D_00171480[];

extern void sceGsDefDispEnv(DisplayState *, s16, s16, s16, s16, s16);
extern s32 func_00138AA0(void *, s16, s16, s16, s16, s16);
extern void gfx_build_frame_blit(s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void func_00126E20(s32);

static inline u64 withFrameBase(u64 frame, u64 base)
{
    return (frame & ~0x1FFULL) | (base & 0x1FFULL);
}

/* Set up the display and both drawing environments, then build the screen packets. */
void func_004588D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u64 *b;
    u64 *p2;
    u64 *p3;
    u64 *p4;
    u64 *p5;
    DisplayState *d;
    s32 i2;
    s32 i3;
    s32 i4;
    s32 i5;
    s32 addr;

    display_settings.f150 = arg0;
    display_settings.f152 = arg1;
    display_settings.f15C = 1;
    display_settings.f16C = 0x31;
    display_settings.f15E = D_001DFCF0[0] >> 13;
    display_settings.f156 = D_001DFCF0[1] >> 13;
    display_settings.f16E = D_001DFCF0[2] >> 13;
    D_0021DA7C = &display_settings;
    display_settings.f170 = 0;
    display_settings.f158 = arg2;
    display_settings.f15A = arg3;
    display_settings.f168 = arg4;
    display_settings.f16A = arg5;
    display_settings.f154 = 0;
    display_settings.f164 = 0;
    sceGsDefDispEnv(&display_settings, 1, arg2, arg3, arg4, arg5);
    F(D_0021DA7C, u64, 0x10) = withFrameBase(F(D_0021DA7C, u64, 0x10), display_settings.f15E);
    if (progressive_scan != 0) {
        F(D_0021DA7C, u64, 0x18) = 0x001BF4FF00834140ULL;
    }
    d = D_0021DA7C;
    D_0021DAA8 = F(d, u64, 0x18) & 0xFFF;
    D_0021DAAC = (F(d, u64, 0x18) >> 12) & 0x7FF;
    D_0021DAB0 = (F(d, u64, 0x18) >> 23) & 0xF;
    D_0021DAB4 = (F(d, u64, 0x18) >> 27) & 0x3;
    D_0021DAB8 = (F(d, u64, 0x18) >> 32) & 0xFFF;
    D_0021DABC = (F(d, u64, 0x18) >> 44) & 0x7FF;
    D_0021DAC0 = D_0021DAA8;
    D_0021DAC4 = D_0021DAAC;
    D_0021DAC8 = D_0021DAB0;
    D_0021DACC = D_0021DAB4;
    D_0021DAD0 = D_0021DAB8;
    D_0021DAD4 = D_0021DABC;
    func_00138AA0((u8 *)d + 0x40, display_settings.f154, display_settings.f150, display_settings.f152, 3, display_settings.f16C);
    F(D_0021DA7C, u64, 0x40) = withFrameBase(F(D_0021DA7C, u64, 0x40), display_settings.f156);
    F(D_0021DA7C, u64, 0x50) = (u64)display_settings.f16E | ((u64)(display_settings.f16C & 0xF) << 24);
    F(D_0021DA7C, u128, 0x30) = 0;
    F(D_0021DA7C, u64, 0x30) = (F(D_0021DA7C, u64, 0x30) & ~0x7FFFULL) | 8;
    F(D_0021DA7C, u64, 0x30) |= 0x8000;
    F(D_0021DA7C, u64, 0x30) = (F(D_0021DA7C, u64, 0x30) & 0x0FFFFFFFFFFFFFFFULL) | 0x1000000000000000ULL;
    F(D_0021DA7C, u64, 0x38) = (F(D_0021DA7C, u64, 0x38) & ~0xFULL) | 0xE;
    func_00138AA0((u8 *)D_0021DA7C + 0xD0, display_settings.f15C, display_settings.f158, display_settings.f15A, 0, 0);
    F(D_0021DA7C, u64, 0xD0) = withFrameBase(F(D_0021DA7C, u64, 0xD0), display_settings.f15E);
    F(D_0021DA7C, u64, 0xE0) = 0x100000000ULL;
    F(D_0021DA7C, u128, 0xC0) = 0;
    F(D_0021DA7C, u64, 0xC0) = (F(D_0021DA7C, u64, 0xC0) & ~0x7FFFULL) | 8;
    F(D_0021DA7C, u64, 0xC0) |= 0x8000;
    F(D_0021DA7C, u64, 0xC0) = (F(D_0021DA7C, u64, 0xC0) & 0x0FFFFFFFFFFFFFFFULL) | 0x1000000000000000ULL;
    F(D_0021DA7C, u64, 0xC8) = (F(D_0021DA7C, u64, 0xC8) & ~0xFULL) | 0xE;

    b = D_0020BF10;
    b[0] = 0x40AB400000000001ULL;
    b[1] = 0xEEEE;
    b[2] = 0x30000;
    b[3] = 0x47;
    b[4] = 5;
    b[5] = 8;
    b[6] = 0x100000261ULL;
    b[7] = 0x14;
    b[8] = ((u64)D_0021DA7C->f156 << 5) | ((u64)(((u16)D_0021DA7C->f150 >> 6) & 0x3F) << 14) |
           ((u64)D_0021DA7C->f154 << 20) | 0xEA8000000ULL;
    b[9] = 6;
    b[10] = 0x4400000000008010ULL;
    b[11] = 0x5353;
    if (progressive_scan != 0) {
        s32 k = 12;
        s32 j;

        for (j = 0; j < 16;) {
            s32 next = j + 1;
            s32 x0;
            s32 x1;

            b[k++] = j * D_0021DA7C->f150;
            x0 = j * 0x280 + 0x7FF8;
            b[k++] = (x0 - (D_0021DA7C->f158 << 3)) | ((u64)(0x7FF8 - (D_0021DA7C->f15A << 3)) << 16);
            b[k++] = (next * D_0021DA7C->f150) | ((u64)D_0021DA7C->f152 << 20);
            x1 = next * 0x280 + 0x7FF8;
            b[k++] = (x1 - (D_0021DA7C->f158 << 3)) | ((u64)((D_0021DA7C->f15A << 3) + 0x7FF8) << 16);
            j = next;
        }
    } else {
        s32 k = 12;
        s32 j;

        for (j = 0; j < 16;) {
            s32 next = j + 1;
            s32 x0;
            s32 x1;

            b[k++] = j * D_0021DA7C->f150;
            x0 = j * D_0021DA7C->f158 + 0x7FF8;
            b[k++] = (x0 - (D_0021DA7C->f158 << 3)) | ((u64)(0x7FF8 - (D_0021DA7C->f15A << 3)) << 16);
            b[k++] = (next * D_0021DA7C->f150) | ((u64)D_0021DA7C->f152 << 20);
            x1 = next * D_0021DA7C->f158 + 0x7FF8;
            b[k++] = (x1 - (D_0021DA7C->f158 << 3)) | ((u64)((D_0021DA7C->f15A << 3) + 0x7FF8) << 16);
            j = next;
        }
    }
    b[76] = 0x4400000000008001ULL;
    b[77] = 0x4410;
    b[78] = 0x181;
    b[79] = 0x80000000ULL;
    b[80] = (0x7FF8 - (D_0021DA7C->f158 << 3)) | ((u64)(0x7FF8 - (D_0021DA7C->f15A << 3)) << 16);
    b[81] = (0x7FF8 - (D_0021DA7C->f158 << 3)) | ((u64)((D_0021DA7C->f15A << 3) + 0x7FF8) << 16);
    gfx_build_frame_blit(0, 0);

    b = D_0020BCB0;
    b[0] = 0x408B400000000001ULL;
    b[1] = 0xEEEE;
    b[2] = 0x31001;
    b[3] = 0x47;
    b[4] = 5;
    b[5] = 8;
    b[6] = 0x100000261ULL;
    b[7] = 0x14;
    b[8] = ((u64)D_0021DA7C->f156 << 5) | ((u64)(((u16)D_0021DA7C->f150 >> 6) & 0x3F) << 14) |
           ((u64)D_0021DA7C->f154 << 20) | 0xEA8000000ULL;
    b[9] = 6;
    b[10] = 0x4400000000008010ULL;
    b[11] = 0x5353;
    p2 = b + 12;
    for (i2 = 0; i2 < 16; i2++) {
        *p2++ = i2 << 9;
        *p2++ = ((i2 << 9) + 0x6FFC) | ((u64)(0x7FFC - (D_0021DA7C->f152 << 3)) << 16);
        *p2++ = ((i2 + 1) << 9) | ((u64)D_0021DA7C->f152 << 20);
        *p2++ = (((i2 + 1) << 9) + 0x6FFC) | ((u64)((D_0021DA7C->f152 << 3) + 0x7FFC) << 16);
    }

    b = D_0020C3F0;
    b[0] = 0x1000000000000001ULL;
    b[1] = 0xE;
    b[2] = 0x30000;
    b[3] = 0x47;
    b[4] = 0x2400000000008001ULL;
    b[5] = 0x10;
    b[6] = 0x106;
    b[7] = 0x80000000ULL;
    b[8] = 0x2400000000008010ULL;
    b[9] = 0x44;
    p3 = b + 10;
    for (i3 = 0; i3 < 16; i3++) {
        *p3++ = ((i3 << 9) + 0x6FF8) | ((u64)(0x7FF8 - (D_0021DA7C->f152 << 3)) << 16);
        *p3++ = (((i3 + 1) << 9) + 0x6FF8) | ((u64)((D_0021DA7C->f152 << 3) + 0x7FF8) << 16);
    }
    copy_aligned(D_0020C540, D_0020C3F0, 0x150);

    b = D_00171200;
    p4 = b + 8;
    for (i4 = 0; i4 < 16; i4++) {
        *p4++ = ((i4 << 9) + 0x6FF8) | ((u64)(0x7FF8 - (D_0021DA7C->f152 << 3)) << 16);
        *p4++ = (((i4 + 1) << 9) + 0x6FF8) | ((u64)((D_0021DA7C->f152 << 3) + 0x7FF8) << 16);
    }

    b = D_00171340;
    p5 = b + 8;
    for (i5 = 0; i5 < 16; i5++) {
        if (progressive_scan != 0) {
            *p5++ = (i5 * 0x280 + 0x6BF8) | ((u64)(0x7FF8 - (D_0021DA7C->f15A << 3)) << 16);
            *p5++ = ((i5 + 1) * 0x280 + 0x6BF8) | ((u64)((D_0021DA7C->f15A << 3) + 0x7FF8) << 16);
        } else {
            *p5++ = ((i5 << 9) + 0x6FF8) | ((u64)(0x7FF8 - (D_0021DA7C->f15A << 3)) << 16);
            *p5++ = (((i5 + 1) << 9) + 0x6FF8) | ((u64)((D_0021DA7C->f15A << 3) + 0x7FF8) << 16);
        }
    }

    addr = D_001DFCF0[1];
    D_00171480[2] = ((s64)addr >> 13) | 0xFFFFFF00080000ULL;
    D_00171480[10] = (u64)((addr >> 8) | 0x24020000) | 0x640000000ULL;
    func_00126E20(0);
}

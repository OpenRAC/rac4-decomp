/* cflags: -fno-sched-spec */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with a `u64 fbp` steering local loaded before each FBP update.
 * It turns the lhu of the FBP field into retail's lh; reading the field inline at the first
 * site alone gives BYTES 1/2824 (1 words differ). Per-loop pointers/counters (p2..p5, i2..i5)
 * are also needed to keep the packet loops apart.
 * Reproduce: python3 tools/check_func.py --version pal func_004590E8 nonmatching/pal/game/func_004590E8.c --diff
 */
#include "common.h"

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
} Type1;

extern Type1 D_00206AC0;
extern Type1 *D_0021DAFC;
extern s32 D_0021DEF4;
extern s32 D_001DFD70[];
extern s32 D_0021DB28;
extern s32 D_0021DB2C;
extern s32 D_0021DB30;
extern s32 D_0021DB34;
extern s32 D_0021DB38;
extern s32 D_0021DB3C;
extern s32 D_0021DB40;
extern s32 D_0021DB44;
extern s32 D_0021DB48;
extern s32 D_0021DB4C;
extern s32 D_0021DB50;
extern s32 D_0021DB54;
extern u64 D_0020BF90[];
extern u64 D_0020BD30[];
extern u64 D_0020C470[];
extern u64 D_0020C5C0[];
extern u64 D_00171280[];
extern u64 D_001713C0[];
extern u64 D_00171500[];

extern void func_001385A0(Type1 *, s16, s16, s16, s16, s16);
extern s32 func_00138AA0(void *, s16, s16, s16, s16, s16);
extern void func_00458F10(s32, s32);
extern void func_00453F30(void *, const void *, u32);
extern void func_00126E20(s32);

/* Set up the display and both drawing environments, then build the screen packets. */
void func_004590E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u64 *b;
    u64 *p2;
    u64 *p3;
    u64 *p4;
    u64 *p5;
    Type1 *d;
    s32 i2;
    s32 i3;
    s32 i4;
    s32 i5;
    s32 addr;
    u64 fbp;

    D_00206AC0.f150 = arg0;
    D_00206AC0.f152 = arg1;
    D_00206AC0.f15C = 1;
    D_00206AC0.f16C = 0x31;
    D_00206AC0.f15E = D_001DFD70[0] >> 13;
    D_00206AC0.f156 = D_001DFD70[1] >> 13;
    D_00206AC0.f16E = D_001DFD70[2] >> 13;
    D_0021DAFC = &D_00206AC0;
    D_00206AC0.f170 = 0;
    D_00206AC0.f158 = arg2;
    D_00206AC0.f15A = arg3;
    D_00206AC0.f168 = arg4;
    D_00206AC0.f16A = arg5;
    D_00206AC0.f154 = 0;
    D_00206AC0.f164 = 0;
    func_001385A0(&D_00206AC0, 1, arg2, arg3, arg4, arg5);
    fbp = D_00206AC0.f15E;
    F(D_0021DAFC, u64, 0x10) = (F(D_0021DAFC, u64, 0x10) & ~0x1FFULL) | (fbp & 0x1FF);
    if (D_0021DEF4 != 0) {
        F(D_0021DAFC, u64, 0x18) = 0x001BF4FF00834140ULL;
    }
    d = D_0021DAFC;
    D_0021DB28 = F(d, u64, 0x18) & 0xFFF;
    D_0021DB2C = (F(d, u64, 0x18) >> 12) & 0x7FF;
    D_0021DB30 = (F(d, u64, 0x18) >> 23) & 0xF;
    D_0021DB34 = (F(d, u64, 0x18) >> 27) & 0x3;
    D_0021DB38 = (F(d, u64, 0x18) >> 32) & 0xFFF;
    D_0021DB3C = (F(d, u64, 0x18) >> 44) & 0x7FF;
    D_0021DB40 = D_0021DB28;
    D_0021DB44 = D_0021DB2C;
    D_0021DB48 = D_0021DB30;
    D_0021DB4C = D_0021DB34;
    D_0021DB50 = D_0021DB38;
    D_0021DB54 = D_0021DB3C;
    func_00138AA0((u8 *)d + 0x40, D_00206AC0.f154, D_00206AC0.f150, D_00206AC0.f152, 3, D_00206AC0.f16C);
    fbp = D_00206AC0.f156;
    F(D_0021DAFC, u64, 0x40) = (F(D_0021DAFC, u64, 0x40) & ~0x1FFULL) | (fbp & 0x1FF);
    F(D_0021DAFC, u64, 0x50) = (u64)D_00206AC0.f16E | ((u64)(D_00206AC0.f16C & 0xF) << 24);
    F(D_0021DAFC, u128, 0x30) = 0;
    F(D_0021DAFC, u64, 0x30) = (F(D_0021DAFC, u64, 0x30) & ~0x7FFFULL) | 8;
    F(D_0021DAFC, u64, 0x30) |= 0x8000;
    F(D_0021DAFC, u64, 0x30) = (F(D_0021DAFC, u64, 0x30) & 0x0FFFFFFFFFFFFFFFULL) | 0x1000000000000000ULL;
    F(D_0021DAFC, u64, 0x38) = (F(D_0021DAFC, u64, 0x38) & ~0xFULL) | 0xE;
    func_00138AA0((u8 *)D_0021DAFC + 0xD0, D_00206AC0.f15C, D_00206AC0.f158, D_00206AC0.f15A, 0, 0);
    fbp = D_00206AC0.f15E;
    F(D_0021DAFC, u64, 0xD0) = (F(D_0021DAFC, u64, 0xD0) & ~0x1FFULL) | (fbp & 0x1FF);
    F(D_0021DAFC, u64, 0xE0) = 0x100000000ULL;
    F(D_0021DAFC, u128, 0xC0) = 0;
    F(D_0021DAFC, u64, 0xC0) = (F(D_0021DAFC, u64, 0xC0) & ~0x7FFFULL) | 8;
    F(D_0021DAFC, u64, 0xC0) |= 0x8000;
    F(D_0021DAFC, u64, 0xC0) = (F(D_0021DAFC, u64, 0xC0) & 0x0FFFFFFFFFFFFFFFULL) | 0x1000000000000000ULL;
    F(D_0021DAFC, u64, 0xC8) = (F(D_0021DAFC, u64, 0xC8) & ~0xFULL) | 0xE;

    b = D_0020BF90;
    b[0] = 0x40AB400000000001ULL;
    b[1] = 0xEEEE;
    b[2] = 0x30000;
    b[3] = 0x47;
    b[4] = 5;
    b[5] = 8;
    b[6] = 0x100000261ULL;
    b[7] = 0x14;
    b[8] = ((u64)D_0021DAFC->f156 << 5) | ((u64)(((u16)D_0021DAFC->f150 >> 6) & 0x3F) << 14) |
           ((u64)D_0021DAFC->f154 << 20) | 0xEA8000000ULL;
    b[9] = 6;
    b[10] = 0x4400000000008010ULL;
    b[11] = 0x5353;
    if (D_0021DEF4 != 0) {
        s32 k = 12;
        s32 j;

        for (j = 0; j < 16;) {
            s32 next = j + 1;
            s32 x0;
            s32 x1;

            b[k++] = j * D_0021DAFC->f150;
            x0 = j * 0x280 + 0x7FF8;
            b[k++] = (x0 - (D_0021DAFC->f158 << 3)) | ((u64)(0x7FF8 - (D_0021DAFC->f15A << 3)) << 16);
            b[k++] = (next * D_0021DAFC->f150) | ((u64)D_0021DAFC->f152 << 20);
            x1 = next * 0x280 + 0x7FF8;
            b[k++] = (x1 - (D_0021DAFC->f158 << 3)) | ((u64)((D_0021DAFC->f15A << 3) + 0x7FF8) << 16);
            j = next;
        }
    } else {
        s32 k = 12;
        s32 j;

        for (j = 0; j < 16;) {
            s32 next = j + 1;
            s32 x0;
            s32 x1;

            b[k++] = j * D_0021DAFC->f150;
            x0 = j * D_0021DAFC->f158 + 0x7FF8;
            b[k++] = (x0 - (D_0021DAFC->f158 << 3)) | ((u64)(0x7FF8 - (D_0021DAFC->f15A << 3)) << 16);
            b[k++] = (next * D_0021DAFC->f150) | ((u64)D_0021DAFC->f152 << 20);
            x1 = next * D_0021DAFC->f158 + 0x7FF8;
            b[k++] = (x1 - (D_0021DAFC->f158 << 3)) | ((u64)((D_0021DAFC->f15A << 3) + 0x7FF8) << 16);
            j = next;
        }
    }
    b[76] = 0x4400000000008001ULL;
    b[77] = 0x4410;
    b[78] = 0x181;
    b[79] = 0x80000000ULL;
    b[80] = (0x7FF8 - (D_0021DAFC->f158 << 3)) | ((u64)(0x7FF8 - (D_0021DAFC->f15A << 3)) << 16);
    b[81] = (0x7FF8 - (D_0021DAFC->f158 << 3)) | ((u64)((D_0021DAFC->f15A << 3) + 0x7FF8) << 16);
    func_00458F10(0, 0);

    b = D_0020BD30;
    b[0] = 0x408B400000000001ULL;
    b[1] = 0xEEEE;
    b[2] = 0x31001;
    b[3] = 0x47;
    b[4] = 5;
    b[5] = 8;
    b[6] = 0x100000261ULL;
    b[7] = 0x14;
    b[8] = ((u64)D_0021DAFC->f156 << 5) | ((u64)(((u16)D_0021DAFC->f150 >> 6) & 0x3F) << 14) |
           ((u64)D_0021DAFC->f154 << 20) | 0xEA8000000ULL;
    b[9] = 6;
    b[10] = 0x4400000000008010ULL;
    b[11] = 0x5353;
    p2 = b + 12;
    for (i2 = 0; i2 < 16; i2++) {
        *p2++ = i2 << 9;
        *p2++ = ((i2 << 9) + 0x6FFC) | ((u64)(0x7FFC - (D_0021DAFC->f152 << 3)) << 16);
        *p2++ = ((i2 + 1) << 9) | ((u64)D_0021DAFC->f152 << 20);
        *p2++ = (((i2 + 1) << 9) + 0x6FFC) | ((u64)((D_0021DAFC->f152 << 3) + 0x7FFC) << 16);
    }

    b = D_0020C470;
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
        *p3++ = ((i3 << 9) + 0x6FF8) | ((u64)(0x7FF8 - (D_0021DAFC->f152 << 3)) << 16);
        *p3++ = (((i3 + 1) << 9) + 0x6FF8) | ((u64)((D_0021DAFC->f152 << 3) + 0x7FF8) << 16);
    }
    func_00453F30(D_0020C5C0, D_0020C470, 0x150);

    b = D_00171280;
    p4 = b + 8;
    for (i4 = 0; i4 < 16; i4++) {
        *p4++ = ((i4 << 9) + 0x6FF8) | ((u64)(0x7FF8 - (D_0021DAFC->f152 << 3)) << 16);
        *p4++ = (((i4 + 1) << 9) + 0x6FF8) | ((u64)((D_0021DAFC->f152 << 3) + 0x7FF8) << 16);
    }

    b = D_001713C0;
    p5 = b + 8;
    for (i5 = 0; i5 < 16; i5++) {
        if (D_0021DEF4 != 0) {
            *p5++ = (i5 * 0x280 + 0x6BF8) | ((u64)(0x7FF8 - (D_0021DAFC->f15A << 3)) << 16);
            *p5++ = ((i5 + 1) * 0x280 + 0x6BF8) | ((u64)((D_0021DAFC->f15A << 3) + 0x7FF8) << 16);
        } else {
            *p5++ = ((i5 << 9) + 0x6FF8) | ((u64)(0x7FF8 - (D_0021DAFC->f15A << 3)) << 16);
            *p5++ = (((i5 + 1) << 9) + 0x6FF8) | ((u64)((D_0021DAFC->f15A << 3) + 0x7FF8) << 16);
        }
    }

    addr = D_001DFD70[1];
    D_00171500[2] = ((s64)addr >> 13) | 0xFFFFFF00080000ULL;
    D_00171500[10] = (u64)((addr >> 8) | 0x24020000) | 0x640000000ULL;
    func_00126E20(0);
}

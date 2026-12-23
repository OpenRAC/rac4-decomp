/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004B7418. */
#include "common.h"

extern u32 D_00356184[];
extern u32 D_00356188[];
extern u32 D_00356190[];
extern u32 D_003561A0[];
extern u32 D_003561A4[];
extern u32 D_003561B0[];

typedef struct S_004B59D8 {
    struct S_004B59D8 *next;
    struct S_004B59D8 *prev;
    u32 addr;
    u32 pad;
    u32 size;
} S_004B59D8;

extern u32 D_00356194;
extern S_004B59D8 *D_003561B8;
extern s32 *D_003561AC;
extern s32 D_003561E4;
extern u32 D_00356200;
extern u32 D_00356204;
extern u32 D_00356208;
extern u32 D_0035618C;
extern u32 D_003561FC;
extern S_004B59D8 *D_003561E8;
extern void func_0011A518(void *, s32, s32);
extern s32 D_003561D0;
extern s32 D_003561E0;
extern u32 D_003561A8[];

typedef struct S_004B7418 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    void *f14;
} S_004B7418;

extern s32 D_003CB990;
extern u32 D_003CB994;
extern s32 D_00356198;
extern s32 D_003561F0;
extern s32 D_003561F4;
extern s32 D_003561F8;
extern u8 D_00356240[];
extern s32 D_003561D4;
extern u32 D_00356180;
extern u8 D_003CF508[];
extern s32 func_00126BA0(S_004B7418 *);
typedef void *(*memset)(void *, s32, s32);
extern void *func_003F9D50(u32);

s32 func_003FB200__pal(void)
{
    S_004B7418 s;
    s32 n;
    s32 r;
    u32 a;

    if (D_003CB990 != 0) {
        D_003CB990++;
        return 0;
    }
    ((memset)func_0011A518)(D_00356240, 0, 0x5E800);
    ((memset)func_0011A518)(&D_003561B8, 0, 0x14);
    D_003561A8[0] = 0;
    D_003CB994 = 0x10;
    D_003561D0 = 0;
    D_0035618C = 0x1000;
    D_00356194 = 0xFFF;
    for (D_00356190[0] = 0; (1L << D_00356190[0]) != D_0035618C; D_00356190[0]++) {
    }
    D_00356180 = (u32)D_00356240;
    D_00356184[0] = (u32)D_00356240 + 0x5E800;
    D_00356188[0] = (u32)D_00356240;
    if (D_003561E0 != 0) {
        D_003561E4 = 1;
    }
    if (D_003561E4 != 0) {
        D_003561D4 = 1;
    }
    D_003561AC = (s32 *)D_00356180;
    n = (u32)(0x5E800 >> D_00356190[0]) / (D_0035618C >> 2) + 1;
    ((memset)func_0011A518)((void *)D_00356180, 0, n * D_0035618C);
    n *= D_0035618C;
    D_00356188[0] += n;
    a = (D_00356188[0] + D_00356194) & ~D_00356194;
    D_003561A0[0] = a - D_00356188[0];
    D_003561A4[0] = (a >> D_00356190[0]) - D_00356190[0];
    D_003561B0[0] = (u32)n >> 2;
    if (D_003CB994 == 0) {
        D_003CB994 = 1;
    }
    D_003CB994 <<= D_00356190[0];
    D_003561E8 = func_003F9D50(0x14);
    ((memset)func_0011A518)(&s, 0, 0x18);
    s.f8 = 1;
    s.f4 = 1;
    s.f14 = D_003CF508;
    r = func_00126BA0(&s);
    D_00356198 = r;
    if (r < 0) {
        return -1;
    }
    D_003CB990++;
    D_003561F0 = 0;
    D_003561F4 = 0;
    D_003561F8 = 0;
    D_00356200 = 0;
    D_003561FC = 0;
    D_00356204 = 0;
    D_00356208 = 0;
    return 0;
}

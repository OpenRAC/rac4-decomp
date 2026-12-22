/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 f24;
    u8 pad28[0x2C - 0x28];
    s32 f2C;
    s32 f30;
    u8 pad34[0x38 - 0x34];
    char f38[0x40];
    u8 pad78[0x98 - 0x78];
    s32 f98;
    u8 pad9C[0x2B8 - 0x9C];
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x2C4 - 0x2C0];
    s32 f2C4;
    s32 f2C8;
    s32 f2CC;
    s32 f2D0;
    s32 f2D4;
    s32 f2D8;
    u8 pad2DC[0x4E4 - 0x2DC];
    f32 f4E4;
    f32 f4E8;
    s32 f4EC;
    s32 f4F0;
    s32 f4F4;
    s32 f4F8;
    s32 f4FC;
    s32 f500;
    s32 f504;
    s32 f508;
    s32 f50C;
    s32 f510;
} Type1;

extern char *func_01EEDCD0(char *dst, char *src, u32 size);
extern void func_01EFBFB4(u8 *p);
extern char D_0019D480[];

void func_01EFB760(Type1 *s0)
{
    func_01EEDCD0(s0->f38, D_0019D480, 0x40);
    func_01EFBFB4((u8 *)s0);
    s0->f2BC = 0;
    s0->f4E8 = 1.0f;
    s0->f2C4 = 0xE;
    s0->f2D0 = 0;
    s0->f2D4 = 0;
    s0->f2D8 = 0;
    s0->f2C8 = -1;
    s0->f2CC = -1;
    s0->f4EC = 0;
    s0->f4F0 = 0;
    s0->f4F4 = 1;
    s0->f4F8 = 1;
    s0->f30 = 0xFF000000;
    s0->f2C = -1;
    s0->f504 = 0xFFFFFF00;
    s0->f98 = 0;
    s0->f2B8 = 1;
    s0->f50C = 0;
    s0->f4FC = -1;
    s0->f500 = 0xFF000000;
    s0->f508 = 0xFFFFFF00;
    s0->f4E4 = s0->f24 - 10.0f;
    s0->f10 = 1;
    s0->f510 = 0;
}

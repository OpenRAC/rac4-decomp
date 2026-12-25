/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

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

extern char *web_copy_string(char *dst, char *src, u32 size);
extern void func_01EFBFB4(u8 *p);
extern char D_0019D500[];

/* Sets a text input tag's defaults: tag name, empty value, colors and sizes. */
void text_input_tag_set_defaults(Type1 *p)
{
    web_copy_string(p->f38, D_0019D500, 0x40);
    func_01EFBFB4((u8 *)p);
    p->f2BC = 0;
    p->f4E8 = 1.0f;
    p->f2C4 = 14;
    p->f2D0 = 0;
    p->f2D4 = 0;
    p->f2D8 = 0;
    p->f2C8 = -1;
    p->f2CC = -1;
    p->f4EC = 0;
    p->f4F0 = 0;
    p->f4F4 = 1;
    p->f4F8 = 1;
    p->f30 = 0xFF000000;
    p->f2C = -1;
    p->f504 = 0xFFFFFF00;
    p->f98 = 0;
    p->f2B8 = 1;
    p->f50C = 0;
    p->f4FC = -1;
    p->f500 = 0xFF000000;
    p->f508 = -0x100;
    p->f4E4 = p->f24 - 10.0f;
    p->f10 = 1;
    p->f510 = 0;
}

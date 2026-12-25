/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "network_string.h"
#include "names/pal/net.h"

extern char D_0019D2B0__pal[];
extern void func_01EF9E18(u8 *layout);

typedef struct {
    u8 pad00[0x2C];
    s32 f2C;
    u32 f30;
    u8 pad34[0x4];
    char name[64];
    u8 pad78[0x20];
    s32 f98;
    u8 pad9C[0x18];
    s32 fB4;
    s32 fB8;
    s32 fBC;
    u8 padC0[0x40];
    s32 f100;
    u8 pad104[0x20];
    s32 f124;
    s32 f128;
    s32 f12C;
    u32 f130;
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    s32 f144;
    s32 f148;
    s32 f14C;
    s32 f150;
    s32 f154;
    f32 f158;
    s32 f15C;
    s32 f160;
    f32 f164;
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
} TextPanel;

/* Initialize the panel name, dimensions, colors and cursor defaults. */
void func_01EF9260__pal(TextPanel *panel)
{
    web_copy_string(panel->name, D_0019D2B0__pal, sizeof(panel->name));
    panel->fB8 = 0x3000;
    panel->f124 = 1;
    panel->f128 = 1;
    panel->f30 = 0xFF000000;
    panel->f2C = -1;
    panel->f12C = -1;
    panel->f134 = -256;
    panel->f148 = -1;
    panel->f158 = 15.0f;
    panel->fBC = 300;
    panel->f130 = 0xFF000000;
    panel->f138 = -256;
    panel->f13C = 1;
    panel->f144 = 14;
    panel->f14C = -1;
    panel->f164 = 15.0f;
    panel->f100 = 2;
    panel->fB4 = 0;
    panel->f140 = 0;
    panel->f150 = 0;
    panel->f15C = 0;
    panel->f154 = 0;
    panel->f160 = 0;
    panel->f16C = 0;
    panel->f170 = 0;
    panel->f168 = 0;
    panel->f174 = 0;
    panel->f178 = 0;
    panel->f98 = 0;
    panel->f17C = 0;
    panel->f180 = 0;
    panel->f184 = 0;
    panel->f188 = 0;
    panel->f18C = 0;
    panel->f190 = 0;
    func_01EF9E18((u8 *)panel);
}

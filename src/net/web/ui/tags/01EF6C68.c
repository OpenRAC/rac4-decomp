/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 {
    u8 pad0[0x18];
    f32 f18;
    f32 f1C;
    u8 pad20[0xC];
    s32 f2C;
    u8 pad30[0x84];
    f32 fB4;
    f32 fB8;
    f32 fBC;
} Type1;

void web_copy_string(void *, s32 *, s32);
extern s32 D_0019CC58[];

/* Sets a widget's default name and copies two layout values, with a scale of 2 and a color of
   -1. */
void func_01EF6C68(Type1 *widget)
{
    web_copy_string((u8 *)widget + 0x38, D_0019CC58, 0x40);
    widget->fB4 = widget->f18;
    widget->fB8 = widget->f1C;
    widget->fBC = 2.0f;
    widget->f2C = -1;
}

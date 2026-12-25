/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -Wa,-G0 */
#include "common.h"
#include "names/net.h"

typedef struct Type1 {
    u8 pad0[0xA0];
    s32 fA0;
    u8 padA4[0x10];
    f32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
} Type1;

void web_copy_string(void *, s32 *, s32);
extern s32 D_0019CA28[];

/* Sets a widget's default name and values, among them a limit of 100000 and a mode of 2. */
void func_01EF60C8(Type1 *widget)
{
    web_copy_string((u8 *)widget + 0x38, D_0019CA28, 0x40);
    widget->fB4 = 100000.0f;
    widget->fB8 = 2;
    widget->fBC = 0;
    widget->fA0 = 0;
    widget->fC0 = 0;
    widget->fC4 = 0;
    widget->fC8 = 0;
    widget->fCC = 0;
}

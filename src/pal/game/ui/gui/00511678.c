#include "common.h"
#include "names/pal/game.h"

typedef struct Type1 {
    u32 f0, f4;
    const void *f8;
    u32 fC;
    u32 f10;
    f32 f14, f18, f1C, f20;
    u32 f24, f28, f2C;
    u32 f30, f34, f38, f3C;
    s32 f40, f44, f48, f4C;
} Type1;
extern u8 D_003D37A8[];
extern Type1 *gui_element_init(Type1 *a0);

/* Builds the derived object: base constructor, method table, default scales and colour, flag 0x100. */
Type1 *func_00511678(Type1 *a0)
{
    gui_element_init(a0);
    a0->f40 = 0;
    a0->f14 = 0.5f;
    a0->f1C = 1.0f;
    a0->f4C = 0;
    a0->f48 = 0;
    a0->f8 = D_003D37A8;
    a0->f18 = 0.5f;
    a0->f30 = 0x60F00000;
    a0->f20 = 1.0f;
    a0->fC |= 0x100;
    return a0;
}

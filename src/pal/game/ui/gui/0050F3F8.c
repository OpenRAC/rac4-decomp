#include "common.h"
#include "names/pal/game.h"

typedef struct Type1 {
    u32 f0, f4;
    const void *f8;
    u32 fC;
    u32 f10;
    u32 f14, f18, f1C, f20, f24, f28, f2C;
    u32 f30, f34;
    s32 f38;
    void *f3C;
    s32 f40, f44, f48, f4C, f50;
    u8 f54;
    s32 f58;
    f32 f5C;
    u8 f60;
    s32 f64;
    f32 f68;
    f32 f6C;
} Type1;
extern u8 D_003D3730[];
extern Type1 *gui_element_init(Type1 *a0);
extern void func_0050F488(Type1 *a0, s32 a1, s32 a2);

/* Builds the derived object: base constructor, method table, defaults, then sets flag 2. */
Type1 *func_0050F3F8(Type1 *a0)
{
    gui_element_init(a0);
    a0->f40 = 0;
    a0->f44 = 0;
    a0->f48 = 0;
    a0->f4C = 0;
    a0->f50 = 0;
    a0->f54 = 0;
    a0->f58 = 0;
    a0->f8 = D_003D3730;
    a0->f30 = 0x80808080;
    a0->f5C = 1.0f;
    a0->f60 = 0x10;
    a0->f68 = 1.0f;
    a0->f6C = 1.0f;
    a0->f64 = 2;
    func_0050F488(a0, 2, 1);
    return a0;
}

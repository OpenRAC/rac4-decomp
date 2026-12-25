#include "common.h"
#include "names/game.h"

typedef struct Resource {
    char pad0[8];
    void *methods;
    char padC[0x24];
    u32 color;
    char pad34[0xC];
    s32 f40, f44, f48, f4C, f50;
    u8 flags;
    char pad55[3];
    s32 f58;
    f32 f5C;
    u8 f60;
    char pad61[3];
    s32 f64;
    f32 f68;
    f32 f6C;
} Resource;

extern Resource *gui_element_init(Resource *resource);
extern void func_0050E3F0(Resource *o, u8 mask, s32 on);
extern char D_003D36F0[];

/* Initializes the resource object and marks it active. */
Resource *func_0050E360(Resource *o)
{
    gui_element_init(o);
    o->methods = D_003D36F0;
    o->color = 0x80808080;
    o->f40 = 0;
    o->f44 = 0;
    o->f48 = 0;
    o->f4C = 0;
    o->f50 = 0;
    o->flags = 0;
    o->f58 = 0;
    o->f5C = 1.0f;
    o->f68 = 1.0f;
    o->f60 = 0x10;
    o->f6C = 1.0f;
    o->f64 = 2;
    func_0050E3F0(o, 2, 1);
    return o;
}

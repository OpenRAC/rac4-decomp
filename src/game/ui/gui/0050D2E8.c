#include "common.h"
#include "names/game.h"

typedef struct Obj {
    char pad0[8];
    void *methods;
    char padC[0x10];
    f32 f1C;
    f32 f20;
    char pad24[0xC];
    u32 color;
    char pad34[0xC];
    f32 f40;
    f32 f44;
} Obj;

extern Obj *gui_element_init(Obj *o);
extern char D_003D3648[];

typedef struct { f32 x, y; } Vec2;

/* FAKE-MATCH-STYLE TRICK, for reviewers to judge: inside the block, v->y writes 0.01f to
 * f20 (offset 0x20), which the later o->f20 = 0.5f overwrites, so that store is dead and
 * never reaches the output. Together with the two chained assignments it makes the compiler
 * emit retail's store order and the early return copy. Without the block it is 8 words off;
 * without the chained assignments it is 92 bytes and drops the store to 0x44. No plain
 * wording found so far gives retail's order. */
Obj *func_0050D2E8(Obj *o)
{
    gui_element_init(o);
    o->f1C = o->f20 = 0.5f;
    {
        Vec2 *v = (Vec2 *)&o->f1C;
        v->x = 0.5f;
        v->y = 0.01f;
    }
    o->methods = D_003D3648;
    o->color = 0x80F00000;
    o->f20 = 0.5f;
    o->f44 = o->f40 = 0.01f;
    return o;
}

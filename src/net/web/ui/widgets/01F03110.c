/* cflags: @ee296 -Os -G0 */
#include "common.h"
typedef struct Item { char pad[0x10]; f32 f10; f32 f14; char pad18[8]; } Item;
typedef struct Obj {
    char pad0[0x18];
    f32 f18;
    char pad1C[8];
    f32 f24;
    char pad28[0x8C];
    s32 fB4;
    char padB8[0x18];
    Item *fD0;
    char padD4[0x1C];
    s32 *fF0;
} Obj;
/* Lays out o->fB4 items in the order of the index list at fF0: each item's offset (f14)
 * is f18 plus the running total, and f24 sums their sizes (f10). */
void func_01F03110(Obj *o)
{
    s32 n = o->fB4;
    s32 i = 0;
    o->f24 = 0.0f;
    if (n > 0) {
        Item *items = o->fD0;
        s32 *idx = o->fF0;
        do {
            Item *it;
            i++;
            it = (Item *)((u32)(*idx++ << 5) + (u32)items);
            it->f14 = o->f18 + o->f24;
            o->f24 += it->f10;
        } while (i < n);
    }
}

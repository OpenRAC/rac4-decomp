/* PAL SCES_532.85 near miss. BYTES 8/532 (6 words differ).
 * First differing words at +0x108, +0x10C, +0x110, +0x114.
 * The two return types now follow the menu implementations. Check the selection updates.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0072AA68 nonmatching/pal/l00_multiplayer_menu/func_L00_0072AA68.c --diff
 */
#include "vu0.h"

extern s32 func_L00_007697C0(s32);
extern s32 func_L00_0071F750(u8 *, s32, s32);

typedef struct Item Item;
typedef struct {
    u8 pad0[0x24];
    void (*setState)(Item *, s32, s32);
    u8 pad28[0x94 - 0x28];
    s32 (*count)(Item *);
    u8 pad98[0xA4 - 0x98];
    void (*select)(Item *, s32);
    s32 (*index)(Item *);
} Methods;

struct Item {
    u8 pad[0x58];
    Methods *methods;
};

s32 func_L00_0072AA68(u8 *arg0, s32 arg1) {
    s32 current;
    Item **items;
    Item **slot;
    Item *a, *b, *c, *d, *e, *f, *g, *h, *i;
    Methods *methods;
    s32 index, count;

    current = *(s32 *)(arg0 + 0x230);
    if ((u32)(current - 4) >= 2U)
        return 0;
    if (arg1 == 1) {
        items = (Item **)(arg0 + 0xB0);
        a = *(Item **)((u32)items + ((current) << 2));
        if (a->methods->index(a) <= 0) {
            func_L00_007697C0(5);
            slot = &*(Item **)((u32)items + ((*(s32 *)(arg0 + 0x230)) << 2));
            b = *slot;
            methods = b->methods;
            count = methods->count(b);
            methods->select(*slot, count - 1);
            return 1;
        }
    }
    if (arg1 == 2) {
        items = (Item **)(arg0 + 0xB0);
        c = *(Item **)((u32)items + ((*(s32 *)(arg0 + 0x230)) << 2));
        index = c->methods->index(c);
        d = *(Item **)((u32)items + ((*(s32 *)(arg0 + 0x230)) << 2));
        count = d->methods->count(d);
        if (index == count - 1) {
            func_L00_007697C0(5);
            e = *(Item **)((u32)items + ((*(s32 *)(arg0 + 0x230)) << 2));
            e->methods->select(e, 0);
            return 1;
        }
    }
    current = *(s32 *)(arg0 + 0x230);
    if (current == 5) {
        if (*(s32 *)(arg0 + 0x268) > 0) {
            if (arg1 == 3) {
                func_L00_007697C0(174);
                f = *(Item **)(arg0 + 0xC0);
                f->methods->setState(f, 4, 0);
                func_L00_0071F750(arg0, 4, 0);
                return 1;
            }
            g = *(Item **)(arg0 + 0xC0);
            g->methods->setState(g, 2, 0);
        }
    } else if (current == 4) {
        if (arg1 == 4) {
            func_L00_007697C0(174);
            h = *(Item **)(arg0 + 0xC4);
            h->methods->setState(h, 4, 0);
            func_L00_0071F750(arg0, 5, 0);
            return 1;
        }
        i = *(Item **)(arg0 + 0xC4);
        i->methods->setState(i, 2, 0);
    }
    return 0;
}

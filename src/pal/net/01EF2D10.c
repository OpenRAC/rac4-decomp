/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Item Item;
typedef struct { char _p0[0xC]; void (*fC)(Item *); } ItemVT;
struct Item { ItemVT *vt; };
extern void *D_0016E518;
extern void func_01EF2DF4(void *);

/* Releases the 128 objects of the table, then frees the shared block. */
void func_01EF2D10(Item **tab) {
    s32 i;
    for (i = 0; i < 128; i++) {
        if (tab[i] != 0) {
            tab[i]->vt->fC(tab[i]);
            tab[i] = 0;
        }
    }
    if (D_0016E518 != 0) {
        func_01EF2DF4(D_0016E518);
        D_0016E518 = 0;
    }
}

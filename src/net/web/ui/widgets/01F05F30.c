/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct {
    void *f0;
} Entry;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Pool;

typedef struct {
    u8 pad0[0x80];
    Pool *f80;
    u8 pad84[0x3C];
    Entry *fC0[100];
    s32 f250;
    u8 pad254[4];
    s32 f258;
} List;

extern char D_0019E200[];
extern void assert_fail(const char *, s32);
extern Entry *func_01EF04A4(s32, s32, s32, s32, const char *);

/* Adds an item to a list, in a new entry of its own; 0 when the list is full. */
s32 func_01F05F30(List *list, void *item) {
    Entry *entry;
    register s32 count __asm__("$3"); /* FAKEMATCH: a pin; local-alloc serves the slot address first and gives it $v1, the disc gives that to count. */

    if (item == NULL) {
        assert_fail(D_0019E200, 0x253);
    }
    if (list->f250 > 100) {
        assert_fail(D_0019E200, 0x254);
    }
    if (list->f258 < list->f250) {
        entry = func_01EF04A4(list->f80->f8, 0x1C, 0, 0x258, D_0019E200);
        count = list->f258;
        entry->f0 = item;
        list->f258 = count + 1;
        list->fC0[count] = entry;
        return 1;
    }
    return 0;
}

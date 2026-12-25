/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/net.h"
typedef struct { void *a; void *b; } Pair;
typedef struct { Pair e[128]; s32 n; } Tab;
extern s32 web_get_heap(void);
extern void func_01EF0550(s32, void *);

static inline s32 get_heap(s32 heap) {
    return heap != 0 ? heap : web_get_heap();
}

/* Frees every key and value string of a pair list and sets its count to 0. */
void func_01EF24D4(Tab *list, s32 heap) {
    s32 i;
    s32 alloc_heap;

    alloc_heap = get_heap(heap);
    for (i = 0; i < list->n; i++) {
        func_01EF0550(alloc_heap, list->e[i].a);
        list->e[i].a = 0;
        func_01EF0550(alloc_heap, list->e[i].b);
        list->e[i].b = 0;
        list->e[i].a = 0;
        list->e[i].b = 0;
    }
    list->n = 0;
}

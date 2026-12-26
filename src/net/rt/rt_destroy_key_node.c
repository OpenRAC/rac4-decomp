/* cflags: @ee296 -O2 -G0 -fno-gcse */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *dme_find_key_node();
extern s32 dme_heap_free();
extern void rt_free_key_entry(void *owner);
extern void rt_unlink_key_entry(void *l, void *n);
extern s32 *dme_key_store[];

// Unlinks the node from the global list, frees its pending entries and releases it through `dme_heap_free`.
void rt_destroy_key_node(void) {
    s32 *nd;
    s32 *lst;
    s32 *lst2;
    s32 s0;
    s32 sp0;

    nd = (s32 *)dme_find_key_node();
    if (nd == 0) {
        return;
    }
    s0 = nd[3];
    if (s0 != 0) {
        do {
            rt_unlink_key_entry(nd, (void *)s0);
            rt_free_key_entry((void *)s0);
            s0 = nd[3];
        } while (s0 != 0);
    }
    if (nd[8] != 0) {
        dme_heap_free(&nd[8]);
    }
    if (nd[7] != 0) {
        sp0 = nd[7];
        dme_heap_free(&sp0);
        nd[7] = 0;
    }
    if (nd[11] != 0) {
        dme_heap_free(&nd[11]);
    }
    if (nd[9] != 0) {
        dme_heap_free(&nd[9]);
    }
    if (nd[10] != 0) {
        dme_heap_free(&nd[10]);
    }
    lst = dme_key_store[0];
    if (lst[0] == (s32)nd) {
        lst[0] = nd[1];
    }
    ((s32 *)nd[1])[0] = nd[0];
    ((s32 *)nd[0])[1] = nd[1];
    lst2 = dme_key_store[0];
    if (lst2[0] == (s32)nd) {
        lst2[0] = 0;
    }
    sp0 = (s32)nd;
    dme_heap_free(&sp0);
}

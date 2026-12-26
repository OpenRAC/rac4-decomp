/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Node Node;
struct Node {
    Node *next;
    s32 count;
    s32 functions[0x20];
};

typedef struct LibcReent {
    u8 pad0[0x148];
    Node *atexit_list;
    Node atexit_first_node;
} LibcReent;

s32 libc_malloc(s32 arg0);

extern LibcReent *libc_impure_ptr_view[];

// Appends arg0 to the global's entry list, allocating a new node when full.
s32 libc_atexit(s32 arg0) {
    Node *node;
    s32 i;

    node = libc_impure_ptr_view[0]->atexit_list;
    if (node == 0) {
        node = (Node *)((u8 *)libc_impure_ptr_view[0] + 0x14C);
        libc_impure_ptr_view[0]->atexit_list = node;
    }
    if (node->count >= 0x20) {
        node = (Node *)libc_malloc(0x88);
        if (node == 0) {
            return -1;
        }
        node->count = 0;
        node->next = libc_impure_ptr_view[0]->atexit_list;
        libc_impure_ptr_view[0]->atexit_list = node;
    }
    i = node->count;
    node->functions[i] = arg0;
    node->count = i + 1;
    return 0;
}

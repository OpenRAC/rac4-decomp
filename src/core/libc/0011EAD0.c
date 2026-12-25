/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/resident_data.h"

typedef struct Node Node;
struct Node {
    Node *f0;
    s32 f4;
    s32 f8[0x20];
};

typedef struct Type1 {
    u8 pad0[0x148];
    Node *f148;
    Node f14C;
} Type1;

s32 func_0011EF60(s32 arg0);

extern Type1 *libc_impure_ptr_view[];

// Appends arg0 to the global's entry list, allocating a new node when full.
s32 func_0011EAD0(s32 arg0) {
    Node *node;
    s32 i;

    node = libc_impure_ptr_view[0]->f148;
    if (node == 0) {
        node = (Node *)((u8 *)libc_impure_ptr_view[0] + 0x14C);
        libc_impure_ptr_view[0]->f148 = node;
    }
    if (node->f4 >= 0x20) {
        node = (Node *)func_0011EF60(0x88);
        if (node == 0) {
            return -1;
        }
        node->f4 = 0;
        node->f0 = libc_impure_ptr_view[0]->f148;
        libc_impure_ptr_view[0]->f148 = node;
    }
    i = node->f4;
    node->f8[i] = arg0;
    node->f4 = i + 1;
    return 0;
}

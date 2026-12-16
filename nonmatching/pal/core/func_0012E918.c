/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 9/92 (6 words differ).
 * First differing words at +0x8, +0x10, +0x2C, +0x30.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_0012E918__pal nonmatching/pal/core/func_0012E918.c --diff
 */
#include "common.h"
typedef struct Node Node;
struct Node {
    Node *next;
    s32 state;
    s32 (*callback)(u32, s32, s32, void *);
    void *data;
};
extern Node *D_001ACE80[];

s32 func_0012E918__pal(u8 flags, s32 a, s32 b, Node *node) {
    s32 result = node->callback(((u32)node << 4) | (flags & 0xFE) | 1, a, b, node->data);
    if (!result) {
        Node *head = D_001ACE80[0];
        D_001ACE80[0] = node;
        node->next = head;
        node->state = 0;
        return -1;
    }
    return result;
}

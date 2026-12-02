/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    char _p8[8];
    s32 field10;
    s32 field14;
    s32 field18;
} Node;

typedef struct {
    Node *head;
    u8 rest[0x100];
} Glob;

extern Glob *D_0016819C;
extern void func_0011A518(void *, s32, s32);
extern Node *func_01EA90F0(s32 id);
extern s32 func_01EA94D0(s32 *out, s64 id);
extern s32 func_01EB3470(s32 arg0, s32 arg1);

s32 func_01EB31D8(s32 arg0, s32 arg1) {
    s32 block;
    Node *n;
    Node *head;
    Node *tail;

    if (func_01EA90F0(arg0) != 0) {
        return 0;
    }
    func_01EA94D0(&block, 0x30);
    n = (Node *)block;
    func_0011A518(n, 0, 0x30);
    if (n == 0) {
        return -1;
    }
    n->field14 = arg1;
    n->field10 = arg0;
    n->field18 = 0;
    head = D_0016819C->head;
    if (head != 0) {
        tail = head->next;
        n->next = tail;
        tail->prev = n;
    } else {
        D_0016819C->head = n;
    }
    D_0016819C->head->next = n;
    n->prev = D_0016819C->head;
    if (arg0 == -1) {
        func_01EB3470(-1, (s32)D_0016819C + 0x104);
    } else if (arg0 < 0) {
        func_01EB3470(arg0, (s32)D_0016819C + 4);
    } else {
        func_01EB3470(arg0, (s32)D_0016819C + 0x84);
    }
    return 0;
}

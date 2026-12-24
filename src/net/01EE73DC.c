/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 pad00[0x14];
    void (*visit)(void *, void *, void *);
} VisitorTable;

typedef struct {
    VisitorTable *vtable;
} Visitor;

extern void *func_01EE3960(void *);
extern void *func_01EE38EC(void *);
extern s32 func_01EE3A84(void *);
extern s32 func_01EE3AC0(void *);
extern void func_01F0C090(void *, s32);
extern char D_0019B460[];

/* Visit every node below the root, descending into nodes that have children. */
void func_01EE73DC(void *context, void *root, Visitor *visitor, s32 depth) {
    void *node;

    for (node = func_01EE3960(root); node != 0; node = func_01EE38EC(node)) {
        switch (func_01EE3A84(node)) {
        case 0:
            func_01F0C090(D_0019B460, 0x45B);
            break;
        case 1:
            visitor->vtable->visit(visitor, node, context);
            break;
        case 2:
        case 3:
            break;
        default:
            func_01F0C090(D_0019B460, 0x465);
            break;
        }
        if (func_01EE3AC0(node) != 0) {
            depth++;
            func_01EE73DC(context, node, visitor, depth);
        }
    }
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"

typedef struct RegistryVisitor RegistryVisitor;
typedef struct { char _p0[0x14]; s32 (*f14)(s32 visitor, s32 node, s32 session); } RegistryVisitorMethods;
struct RegistryVisitor { RegistryVisitorMethods *vt; };

extern s32 func_01EE38EC(s32 *node);
extern s32 func_01EE3960(void *parent);
extern s32 func_01EE3A84(void *node);
extern s32 func_01EE3AC0(void *node);
extern u8 D_0019B460[];

/* Visits the registry nodes in order, then walks each node's child chain. */
void func_01EE73DC__pal(void *session, void *parent, RegistryVisitor *visitor, s32 initial_depth)
{
    void *node;
    s32 depth;

    depth = initial_depth;
    node = (void *)(u32)func_01EE3960(parent);
    if (node != 0) {
        do {
            switch (func_01EE3A84(node)) {
            case 0:
                func_01F0C090((char *)D_0019B460, 0x45B);
                break;
            case 1:
                visitor->vt->f14((s32)(u32)visitor, (s32)(u32)node, (s32)(u32)session);
                break;
            case 2:
                break;
            case 3:
                break;
            default:
                func_01F0C090((char *)D_0019B460, 0x465);
                break;
            }
            if (func_01EE3AC0(node) != 0) {
                depth += 1;
                func_01EE73DC__pal(session, node, visitor, depth);
            }
            node = (void *)(u32)func_01EE38EC(node);
        } while (node != 0);
    }
}

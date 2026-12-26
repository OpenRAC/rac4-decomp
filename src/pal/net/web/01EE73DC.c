/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct RegistryVisitor RegistryVisitor;
typedef struct { char _p0[0x14]; s32 (*f14)(s32 visitor, s32 node, s32 session); } RegistryVisitorMethods;
struct RegistryVisitor { RegistryVisitorMethods *vt; };

extern s32 xml_node_next(s32 *node);
extern s32 xml_node_first_child(void *parent);
extern s32 xml_node_type(void *node);
extern s32 xml_node_has_children(void *node);
extern u8 str_cpage_cpp[];

/* Visits the registry nodes in order, then walks each node's child chain. */
void func_01EE73DC__pal(void *session, void *parent, RegistryVisitor *visitor, s32 initial_depth)
{
    void *node;
    s32 depth;

    depth = initial_depth;
    node = (void *)(u32)xml_node_first_child(parent);
    if (node != 0) {
        do {
            switch (xml_node_type(node)) {
            case 0:
                assert_fail((char *)str_cpage_cpp, 0x45B);
                break;
            case 1:
                visitor->vt->f14((s32)(u32)visitor, (s32)(u32)node, (s32)(u32)session);
                break;
            case 2:
                break;
            case 3:
                break;
            default:
                assert_fail((char *)str_cpage_cpp, 0x465);
                break;
            }
            if (xml_node_has_children(node) != 0) {
                depth += 1;
                func_01EE73DC__pal(session, node, visitor, depth);
            }
            node = (void *)(u32)xml_node_next(node);
        } while (node != 0);
    }
}

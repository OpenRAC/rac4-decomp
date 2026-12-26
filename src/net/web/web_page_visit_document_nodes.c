/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x14];
    void (*visit)(void *, void *, void *);
} VisitorTable;

typedef struct {
    VisitorTable *vtable;
} Visitor;

extern void *xml_node_first_child(void *);
extern void *xml_node_next(void *);
extern s32 xml_node_type(void *);
extern s32 xml_node_has_children(void *);
extern void assert_fail(void *, s32);
extern char str_cpage_cpp[];

/* Visit every node below the root, descending into nodes that have children. */
void web_page_visit_document_nodes(void *context, void *root, Visitor *visitor, s32 depth) {
    void *node;

    for (node = xml_node_first_child(root); node != 0; node = xml_node_next(node)) {
        switch (xml_node_type(node)) {
        case 0:
            assert_fail(str_cpage_cpp, 0x45B);
            break;
        case 1:
            visitor->vtable->visit(visitor, node, context);
            break;
        case 2:
        case 3:
            break;
        default:
            assert_fail(str_cpage_cpp, 0x465);
            break;
        }
        if (xml_node_has_children(node) != 0) {
            depth++;
            web_page_visit_document_nodes(context, node, visitor, depth);
        }
    }
}

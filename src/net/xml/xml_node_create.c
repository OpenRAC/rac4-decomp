/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[0x1C]; s32 f1C; s32 pool; void *name; char _p28[8]; } XmlNode;
extern XmlNode *xml_pool_alloc(s32, s32);
extern void *libc_memset(void *, s32, u32);
extern void *xml_pool_strdup(s32, s32, s32);
/* Allocates an element node from the pool, with a copy of the name if one is given. */
XmlNode *xml_node_create(s32 name, s32 pool) {
    XmlNode *node = xml_pool_alloc(pool, sizeof(XmlNode));
    void *r;
    if (node == 0) {
        return 0;
    }
    libc_memset(node, 0, sizeof(XmlNode));
    node->f1C = 1;
    node->pool = pool;
    if (name != 0) {
        r = xml_pool_strdup(pool, name, 0);
        node->name = r;
        if (r == 0) {
            return 0;
        }
    }
    return node;
}

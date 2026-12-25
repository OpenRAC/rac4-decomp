/* cflags: @ee296 -O2 -G0 -fno-align-jumps */
#include "common.h"
#include "names/net.h"

extern void xml_pool_destroy(void *);
/* Frees the memory pool that owns the node. */
void xml_node_free(void **node)
{
    if (node) xml_pool_destroy(node[8]);
}

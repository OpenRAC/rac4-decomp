/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void ber_node_set_header(u8 *descriptor, u32 flags, u32 type, u32 properties);
extern void ber_node_set_content(u8 *descriptor, const void *data, u32 length);

/* Sets a node header and content, and ORs extra flag bits into it. */
void ber_node_set(u8 *node, u32 tag_class, u32 tag, const void *content, u32 length, u32 header_flags, u32 extra_flags)
{
    ber_node_set_header(node, tag_class, tag, header_flags);
    ber_node_set_content(node, content, length);
    node[0x16] |= extra_flags;
}

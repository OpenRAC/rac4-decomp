/* cflags: -O2 -G8 */
#include "common.h"
#include "names/net.h"

s32 xml_node_add_text(s32 value);

/* XML tree builder's text handler: appends character data to the current element. Returns 0. */
s32 xml_dom_text(void *builder) {
    u32 nonzero;
    s32 argument;
    s64 word;

    word = *(s32 *)((u8 *)builder + 4);
    nonzero = word;
    argument = *(s32 *)((u8 *)builder + 4);
    if (nonzero != 0) {
        xml_node_add_text(argument);
    }
    return 0;
}

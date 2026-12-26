/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 string_compare_ignore_case(s8 *arg0, s8 *arg1);
extern s32 xml_node_attribute(s32,void *);
extern s32 ticker_type_names[];
extern s32 str_type_8[];

/* Matches an attribute of the XML element `arg1` against two names, ignoring case, and stores
   the matching index in `*out_index`. Returns 0 when there is no match. */
s32 ticker_tag_read_type(s32 arg0, s32 node, u32 *out_index) {
    s32 *names;
    s32 name;
    s32 value;
    u32 i;

    value = xml_node_attribute(node, str_type_8);
    if (value != 0) {
        i = 0;
        names = ticker_type_names;
loop_2:
        name = *names;
        names += 1;
        if (string_compare_ignore_case(value, name) == 0) {
            *out_index = i;
            return 1;
        }
        i += 1;
        if (i >= 2U) {
            goto block_7;
        }
        goto loop_2;
    }
block_7:
    return 0;
}

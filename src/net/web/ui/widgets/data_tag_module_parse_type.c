/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *xml_node_attribute(s32, s32);
extern s32 libc_strcmp(char *, char *);
extern char *data_tag_type_names[];
/* Looks up the named attribute among the three strings at `data_tag_type_names` and returns its index
   through out_index; same body as `data_tag_parse_type`. */
s32 data_tag_module_parse_type(s32 arg0, s32 node, s32 attribute_name, s32 *out_index) {
    char *s = xml_node_attribute(node, attribute_name);
    s32 i;
    if (s != NULL) {
        for (i = 0; i < 0x3; i++) {
            if (libc_strcmp(s, data_tag_type_names[i]) == 0) {
                *out_index = i;
                return 1;
            }
        }
    }
    return 0;
}

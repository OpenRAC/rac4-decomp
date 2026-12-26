/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *xml_node_attribute(s32, s32);
extern s32 libc_strcmp(char *, char *);
extern char *image_type_attribute_names[];
/* Looks up an attribute of the node and writes its index among the four names at `image_type_attribute_names`.
   Returns 1 if found, else 0. */
s32 image_tag_parse_type(s32 arg0, s32 node, s32 attribute, s32 *out_type) {
    char *value = xml_node_attribute(node, attribute);
    s32 i;
    if (value != NULL) {
        for (i = 0; i < 4; i++) {
            if (libc_strcmp(value, image_type_attribute_names[i]) == 0) {
                *out_type = i;
                return 1;
            }
        }
    }
    return 0;
}

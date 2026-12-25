/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern char *xml_node_attribute(s32, s32);
extern s32 libc_strcmp(char *, char *);
extern char *D_0016E598[];
/* Looks up an attribute of the node and writes its index among the four names at D_0016E598.
   Returns 1 if found, else 0. */
s32 func_01EF89D8(s32 arg0, s32 node, s32 attribute, s32 *out_type) {
    char *value = xml_node_attribute(node, attribute);
    s32 i;
    if (value != NULL) {
        for (i = 0; i < 4; i++) {
            if (libc_strcmp(value, D_0016E598[i]) == 0) {
                *out_type = i;
                return 1;
            }
        }
    }
    return 0;
}

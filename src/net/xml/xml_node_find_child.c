/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(void *, const u8 *);

/* Returns the first child element whose name equals the given one, or null. */
void *xml_node_find_child(void **element, const u8 *name) {
    void **child;
    void *temp_v0;

    if (element == NULL) {
        return NULL;
    }
    child = element[2];
    while (child != NULL) {
        temp_v0 = child[9];
        if (temp_v0 != NULL && libc_strcmp(temp_v0, name) == 0) {
            return child;
        }
        child = child[0];
    }
    return NULL;
}

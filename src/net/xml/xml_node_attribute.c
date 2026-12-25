/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(void *arg0, const u8 *arg1);

/* Returns the value of the named attribute, or 0 if there is none. */
s32 xml_node_attribute(void *element, const u8 *name) {
    void *attribute;
    s32 var_v0;

    if (element == NULL) {
        return 0;
    }
    attribute = *(void **)((u8 *)element + 0x10);
    while (attribute != NULL) {
        var_v0 = *(s32 *)((u8 *)attribute + 0x24);
        if (var_v0 != 0) {
            if (libc_strcmp((void *)var_v0, name) == 0) {
                return *(s32 *)((u8 *)attribute + 0x28);
            }
        }
        attribute = *(void **)attribute;
    }
    return 0;
}

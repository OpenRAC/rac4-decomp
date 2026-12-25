/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_strlen(u8 *);
extern void *xml_node_add_child(void *, s32);
extern void *xml_pool_alloc(s32, s32);
extern s32 xml_pool_str_append(s32, s32, s32, u8 *, s32);

/* Appends text (measured when the length is 0) to the element's last text child, creating one if
   needed. Returns the text node. */
void *xml_node_add_text(u8 *element, u8 *text, s32 length) {
    s32 var_s1 = length;
    u8 *text_node;
    void *temp_v0;
    s32 pool;

    if (element == NULL || text == NULL) {
        return NULL;
    }
    if (var_s1 == 0) {
        var_s1 = libc_strlen(text);
    }
    text_node = *(u8 **)(element + 0xC);
    if (text_node != NULL && *(s32 *)(text_node + 0x1C) == 3) {
        *(s32 *)(text_node + 0x28) = xml_pool_str_append(*(s32 *)(element + 0x20), *(s32 *)(text_node + 0x28), *(s32 *)(text_node + 0x2C), text, var_s1);
        *(s32 *)(text_node + 0x2C) += var_s1;
    } else {
        text_node = xml_node_add_child(element, 0);
        if (text_node == NULL) {
            return NULL;
        }
        pool = *(s32 *)(element + 0x20);
        *(s32 *)(text_node + 0x1C) = 3;
        temp_v0 = xml_pool_alloc(pool, var_s1 + 1);
        *(void **)(text_node + 0x28) = temp_v0;
        if (temp_v0 == NULL) {
            return NULL;
        }
        libc_memcpy(temp_v0, text, var_s1);
        *(u8 *)(*(u8 **)(text_node + 0x28) + var_s1) = 0;
        *(s32 *)(text_node + 0x2C) = var_s1;
    }
    return text_node;
}

/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s64 length;
    u8 *content;
    u8 pad[0xA];
    u8 flags;
    u8 first_byte;
} BerNode;

extern s32 ber_node_check_type(BerNode *arg0, s32 arg1);

/* Reads the value of an INTEGER node as a signed integer of up to 8 bytes. Returns 0, 9 if too
   long, or a type error. */
s32 ber_node_get_integer(BerNode *node, s64 *value) {
    s32 status;
    u32 length;
    u32 i;
    u8 *p;
    u8 c;
    s64 v;

    status = ber_node_check_type(node, 2);
    if (status != 0) {
        return status;
    }
    i = (node->flags >> 2) & 1;
    length = node->length;
    if (length == 0) {
        *value = 0;
        return 0;
    }
    if (length > 8) {
        return 9;
    }
    p = node->content;
    if (i) {
        c = node->first_byte;
    } else {
        c = *p++;
    }
    v = (c & 0x80) ? -0x100 : 0;
    for (i = 1; v |= c, i < length; i++) {
        c = *p++;
        v <<= 8;
    }
    *value = v;
    return 0;
}

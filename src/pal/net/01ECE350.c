/* cflags: @ee296 -O2 -G0 */
#include "pal/net_registry.h"

typedef struct {
    u8 kind, count;
    u16 id;
} Header;
typedef struct {
    u8 pad[8];
    u8 kind;
    u8 gap[3];
    s32 handle;
    u8 gap10[20];
    u8 *a, *b;
    u8 gap2C[24];
    s32 *times;
} Node;
extern s32 *D_00167EFC;
extern Node *func_01EC98E8(u32);
extern void *func_0011A370(void *, const void *, u32);
extern void func_01EC9BA0(s32, s32, u32);

/* The dispatcher supplies complete field payloads. Validate each field before using its layout. */
s32 func_01ECE350__pal(s32 a, s32 b, u32 index, Header *h) {
    u32 i = 0;
    s32 length;
    u8 *p;
    NetRegistryLayout *layout;
    Node *node;
    NetRegistryField *field;
    u32 code;
    if (index >= 256)
        return -1;
    if (h->id >= D_00167F38->limit)
        return -1;
    layout = &D_00167F38->layouts[h->kind];
    length = 4;
    p = (u8 *)(h + 1);
    if (!layout)
        return -1;
    node = func_01EC98E8(h->id);
    if (!node) {
        while (i < h->count) {
            code = *p++;
            if ((s32)code >= layout->count)
                return -1;
            length++;
            field = layout->fields[code];
            if (!field)
                return -1;
            i++;
            p += field->size * field->count;
            length += field->size * field->count;
        }
    } else {
        if (node->kind != h->kind)
            return -1;
        i = 0;
        while (i < h->count) {
            u8 *first, *second;
            code = *p++;
            if ((s32)code >= layout->count)
                return -1;
            length++;
            field = layout->fields[code];
            if (!field)
                return -1;
            i++;
            first = node->a + layout->offsets[code];
            second = node->b + layout->offsets[code];
            func_0011A370(first, p, field->size * field->count);
            func_0011A370(second, p, field->size * field->count);
            p += field->size * field->count;
            length += field->size * field->count;
            node->times[code] = D_00167EFC[4];
            func_01EC9BA0(node->handle, h->id, code);
        }
    }
    return length;
}

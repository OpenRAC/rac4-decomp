/* cflags: @ee296 -O2 -G0 */
#include "pal/net_registry.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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
extern s32 *dme_runtime;
extern Node *net_object_get(u32);
extern void *libc_memcpy(void *, const void *, u32);
extern void net_object_call_owner_handler(s32, s32, u32);

/* The dispatcher supplies complete field payloads. Validate each field before using its layout. */
s32 net_handle_object_update(s32 conn, s32 b, u32 sender, Header *header) {
    u32 i = 0;
    s32 length;
    u8 *p;
    NetRegistryLayout *object_class;
    Node *object;
    NetRegistryField *field;
    u32 field_index;
    if (sender >= 256)
        return -1;
    if (header->id >= net_object_context->limit)
        return -1;
    object_class = &net_object_context->layouts[header->kind];
    length = 4;
    p = (u8 *)(header + 1);
    if (!object_class)
        return -1;
    object = net_object_get(header->id);
    if (!object) {
        while (i < header->count) {
            field_index = *p++;
            if ((s32)field_index >= object_class->count)
                return -1;
            length++;
            field = object_class->fields[field_index];
            if (!field)
                return -1;
            i++;
            p += field->size * field->count;
            length += field->size * field->count;
        }
    } else {
        if (object->kind != header->kind)
            return -1;
        i = 0;
        while (i < header->count) {
            u8 *first, *second;
            field_index = *p++;
            if ((s32)field_index >= object_class->count)
                return -1;
            length++;
            field = object_class->fields[field_index];
            if (!field)
                return -1;
            i++;
            first = object->a + object_class->offsets[field_index];
            second = object->b + object_class->offsets[field_index];
            libc_memcpy(first, p, field->size * field->count);
            libc_memcpy(second, p, field->size * field->count);
            p += field->size * field->count;
            length += field->size * field->count;
            object->times[field_index] = dme_runtime[4];
            net_object_call_owner_handler(object->handle, header->id, field_index);
        }
    }
    return length;
}

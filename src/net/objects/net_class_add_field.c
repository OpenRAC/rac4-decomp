/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct B16 {
    u8 b[16];
} B16;
typedef struct Ent {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    B16 f10;
} Ent;
typedef struct Ctx {
    char pad0[0xF8];
    u32 fF8;
    u32 fFC;
    char pad100[0x114 - 0x100];
    u32 f114;
    char pad118[0x168 - 0x118];
    Ent *f168;
} Ctx;

extern Ctx *net_object_context;
extern u32 net_class_field_count;
extern s32 *net_class_field_indices;

/* Adds a field (offset, element size, type, element count, optional 16 bytes of extra data) to
   the class being built and stores its index in it through `out_index`. Returns 0 or an error code,
   0x1F when the class data exceeds 0x1DA bytes. */
s32 net_class_add_field(u32 *out_index, s32 offset, s32 size, s32 type, s32 count, B16 *extra) {
    s32 total_size;
    u32 i;
    u32 n;
    u32 cnt;
    Ent *p;
    Ent *field;

    total_size = 0;
    if (out_index == 0) {
        return 0x17;
    }
    if (offset < 0) {
        return 0x17;
    }
    if (size <= 0) {
        return 0x17;
    }
    if (count <= 0) {
        return 0x17;
    }
    cnt = net_object_context->fFC;
    if (net_class_field_count >= cnt) {
        return 8;
    }
    n = net_object_context->f114;
    if (n >= net_object_context->fF8 * cnt) {
        return 8;
    }
    for (i = 0; i < net_class_field_count; i++) {
        p = &net_object_context->f168[n - net_class_field_count + i];
        total_size += p->f4 * p->f8;
    }
    total_size += size * count;
    if ((u32)total_size >= 0x1DB) {
        return 0x1F;
    }
    field = net_object_context->f168 + net_object_context->f114;
    if (field == 0) {
        return 0xA;
    }
    field->f0 = offset;
    field->f4 = size;
    field->fC = type;
    field->f8 = count;
    if (extra != 0) {
        field->f10 = *extra;
    }
    net_class_field_indices[net_class_field_count] = net_object_context->f114;
    *out_index = net_class_field_count;
    net_class_field_count++;
    net_object_context->f114++;
    return 0;
}

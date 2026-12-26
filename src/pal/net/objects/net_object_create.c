/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    char _p0[0x4];
    s32 f4;
    s32 f8;
} Field;

typedef struct {
    u32 data_size;
    s32 field_count;
    char _p8[0x28 - 0x8];
    Field **fields;
    s32 *f2C;
} Layout;

typedef struct {
    s32 id;
    s32 slot_state;
    u8 type_index;
    u8 chooser;
    u8 fA;
    u8 fB;
    s32 owner;
    s32 sender;
    char name[0x24 - 0x14];
    u8 *data;
    u8 *copy;
    char _p2C[0x34 - 0x2C];
    s32 send_time;
    s32 user_value;
    s32 f3C;
    s32 *sent;
    s32 *field_sent;
    char _p48[0x50 - 0x48];
} Entry;

typedef struct {
    char _p0[0xF8];
    u32 max_object_types;
    char _pFC[4];
    u32 max_objects;
    char _p104[0x1C];
    u32 used_slot_count;
    char _p124[0x138 - 0x124];
    struct Owner *group;
    char _p13C[0x16C - 0x13C];
    Layout *layouts;
    char _p170[0x17C - 0x170];
    Entry **objects;
} Ctx;

typedef struct Owner {
    char _p0[0x404];
    s32 local_index;
    char _p408[0x460 - 0x408];
    s32 max_clients;
} Owner;

typedef struct {
    u8 pad00[8];
    u32 first;
    s32 count;
} Range;

extern Ctx *net_object_context;
extern Ctx net_context;
extern s32 *dme_runtime;
extern s32 net_client_record_get(s32 group, u32 index);
extern void *dme_alloc_zeroed(u32 size);
extern void dme_free_slot(void *address);
extern void *libc_strncpy(void *, const void *, u32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 net_object_link(u32 id);

/* Reserve a free group entry, allocate its field buffers, and add it to the group. */
s32 net_object_create(s32 *out, s32 mode, s32 flagA, s32 delay, s32 flag9, s32 value, s32 flagB, const void *src, const char *name, u32 type)
{
    Entry *entry = NULL;
    Owner *group;
    Range *range;
    Layout *layout;
    u32 first;
    s32 count;
    u32 i;
    u32 size;

    if (!out)
        return 0x17;
    *out = -1;
    if (!name)
        return 0x17;
    if (type >= net_object_context->max_object_types)
        return 0x17;
    group = net_context.group;
    if (!group)
        return 0x17;
    if (group->local_index == 0x100)
        return 0x15;
    range = (Range *)net_client_record_get((s32)group, group->local_index);
    if (!range)
        return 0x15;
    if (range->count <= 0)
        return 0x13;
    i = range->first;
    count = range->count;
    layout = &net_context.layouts[type];
    for (first = i; i < first + count; i++) {
        if (i >= net_object_context->max_objects)
            return 8;
        if (net_context.objects[i])
            continue;
        size = net_context.layouts[type].data_size;
        entry = dme_alloc_zeroed(sizeof(Entry));
        if (!entry)
            return 0x16;
        entry->slot_state = 2;
        if (mode == 2)
            entry->owner = -1;
        else
            entry->owner = group->local_index;
        entry->sender = group->local_index;
        entry->fA = flagA;
        entry->fB = flagB;
        entry->chooser = flag9;
        entry->send_time = dme_runtime[4] + delay;
        entry->data = dme_alloc_zeroed(size);
        entry->copy = dme_alloc_zeroed(size);
        entry->sent = dme_alloc_zeroed(group->max_clients * 4);
        entry->field_sent = dme_alloc_zeroed(layout->field_count * 4);
        if (!entry->data || !entry->copy || !entry->sent || !entry->field_sent) {
            dme_free_slot(&entry->data);
            dme_free_slot(&entry->copy);
            dme_free_slot(&entry->sent);
            dme_free_slot(&entry->field_sent);
            dme_free_slot(&entry);
            return 0x16;
        }
        libc_strncpy(entry->name, name, 15);
        entry->name[15] = 0;
        entry->type_index = type;
        entry->f3C = 0;
        entry->user_value = value;
        if (src)
            libc_memcpy(entry->data, src, size);
        if (net_context.used_slot_count < i + 1)
            net_context.used_slot_count = i + 1;
        entry->id = i;
        net_context.objects[i] = entry;
        net_object_link(i);
        *out = i;
        return 0;
    }
    return 0x13;
}

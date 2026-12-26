/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 id;
    u32 size, count;
    u32 reserved, interval, enabled;
    u8 pad18[4];
    u8 flags;
} Field;
typedef struct {
    s32 id, count;
    u8 pad08[32];
    Field **fields;
    u32 *offsets;
} Layout;
typedef struct {
    u8 type;
    u8 pad01[27];
    u8 *current, *previous;
    s32 upper, lower;
    u8 pad2C[16];
    u32 *timestamps;
} Record;
typedef struct { u32 words[8]; s32 start, end; } Mask;
typedef struct { u8 pad00[0xF8]; u32 count; } Limits;
typedef struct { u8 pad00[16]; u32 clock; } Owner;
extern Limits *net_object_context_pal;
extern Owner *D_00167F7C__pal;
extern Layout *D_001B7444__pal;
extern s32 net_object_field_changed(Record *, u32, u32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 dme_include_recipient(Mask *, s32);

/* Encode selected fields and update cached values and send times. */
s32 net_object_pack_changed_fields(Record *record, u32 channel, u8 force, Mask *mask, u8 *flags, u8 *out, u32 *length)
{
    u8 emitted = 0;
    u8 i;
    Layout *layout;

    if (!out)
        return 0;
    if (!length)
        return 0;
    if (!record)
        return 0;
    if (record->type >= net_object_context_pal->count)
        return 0;
    layout = &D_001B7444__pal[record->type];
    if (!layout)
        return 0;
    mask->start = 0;
    mask->end = layout->count;
    for (i = 0; i < layout->count; ++i) {
        Field *field;
        s32 *bits;
        u32 shift;
        u8 *src, *dst;

        if (*length > 510)
            continue;
        field = layout->fields[i];
        if (!field)
            continue;
        if (i < 32) {
            bits = &record->lower;
            shift = i;
        } else {
            bits = &record->upper;
            shift = i >> 1;
        }
        if ((*bits >> shift) & 1) {
            src = record->current + layout->offsets[i];
            dst = record->previous + layout->offsets[i];
        } else {
            if (!field->enabled)
                continue;
            if (!force && record->timestamps[i] + field->interval >= D_00167F7C__pal->clock)
                continue;
            src = record->current + layout->offsets[i];
            dst = record->previous + layout->offsets[i];
            if (!net_object_field_changed(record, channel, i))
                continue;
        }
        if (field->size * field->count + 1 > 510 - *length)
            continue;
        *out++ = i;
        ++*length;
        libc_memcpy(out, src, field->size * field->count);
        out += field->size * field->count;
        *length += field->size * field->count;
        ++emitted;
        dme_include_recipient(mask, i);
        *flags |= field->flags;
        libc_memcpy(dst, src, field->size * field->count);
        record->timestamps[i] = D_00167F7C__pal->clock;
    }
    return emitted;
}

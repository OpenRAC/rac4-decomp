/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "pal/net_transfer_field.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x28];
    NetField **fields;
    u32 *offsets;
} NetLayout;

typedef struct {
    u8 type;
    u8 pad01[0x1B];
    u8 *source;
    u8 *destination;
} NetTransfer;

extern NetLayout *net_object_layouts;
extern s32 net_field_has_changed(NetField *, u8 *, u8 *);

/* Transfers an indexed field with its handler or by iterating the elements. */
s32 net_object_field_changed(NetTransfer *request, s32 argument, u32 which)
{
    NetLayout *layout;
    NetField *field;
    u8 *source;
    u8 *destination;
    u32 offset;

    which &= 0xFF;
    if (request == NULL) {
        return 0;
    }
    layout = (NetLayout *)((u32)net_object_layouts + 0x30U * request->type);
    if (layout == NULL) {
        return 0;
    }
    field = layout->fields[which];
    if (field == NULL) {
        return 0;
    }
    offset = layout->offsets[which];
    source = (u8 *)((u32)request->source + offset);
    if (source == NULL) {
        return 0;
    }
    destination = (u8 *)((u32)request->destination + offset);
    if (destination == NULL) {
        return 0;
    }
    if (field->mode == 5) {
        NetTransferArgs args;
        args.arg = argument;
        args.field = which;
        args.source = source;
        args.size = field->size;
        args.destination = destination;
        args.count = field->count;
        if (field->comparison.transfer != NULL) {
            return field->comparison.transfer(&args);
        }
    } else {
        s32 i;
        for (i = 0; i < field->count; i++) {
            if (net_field_has_changed(field, source, destination) != 0) {
                return 1;
            }
            source += field->size;
            destination += field->size;
        }
    }
    return 0;
}

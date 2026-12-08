/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 42/316 (24 words differ).
 *
 * Saved-register selection, callback argument stores and the null-field path's delay slots still differ.
 * 2/2 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01ECC080 nonmatching/pal/net/func_01ECC080.c --diff
 */
#include "common.h"

typedef struct {
    s32 arg;
    u32 field;
    s32 size;
    s32 count;
    u8 *source;
    u8 *destination;
} NetTransferArgs;

typedef struct {
    u8 pad00[4];
    s32 size;
    s32 count;
    u8 pad0C[8];
    s32 type;
    s32 (*transfer)(NetTransferArgs *);
} NetField;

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

extern NetLayout *D_001B7444;
extern s32 func_01ECBA88(NetField *, u8 *, u8 *);

/* Transfers an indexed field with its handler or by iterating the elements. */
s32 func_01ECC080(NetTransfer *request, s32 argument, u32 which)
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
    layout = (NetLayout *)((u32)D_001B7444 + 0x30U * request->type);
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
    if (field->type == 5) {
        NetTransferArgs args;
        args.arg = argument;
        args.field = which;
        args.source = source;
        args.destination = destination;
        args.size = field->size;
        args.count = field->count;
        if (field->transfer == NULL) {
            return 0;
        }
        return field->transfer(&args);
    } else {
        s32 i;
        for (i = 0; i < field->count; i++) {
            if (func_01ECBA88(field, source, destination) != 0) {
                return 1;
            }
            source += field->size;
            destination += field->size;
        }
    }
    return 0;
}

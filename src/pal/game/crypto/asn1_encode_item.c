/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005103A0. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { s32 length; s32 f4; s32 tag; } Asn1QueuedItem;

typedef struct {
    s32 f0;
    u32 depth;
    s32 capacity;
    Asn1QueuedItem **frames;
    s32 f10;
    s32 f14;
    s32 error_path;
} Asn1EncodeCtx;

typedef struct Asn1Item {
    u32 flags;
    s32 f4;
    s32 (*handler)(Asn1EncodeCtx *, s32, s32, void *);
    s32 slot_index;
    s32 f10;
} Asn1Item;

extern u8 ber_constructed_marker[];

/* Encodes the value described by an item table entry, recursing over child items for constructed
   and repeated types; the outermost call closes an indefinite length and flushes the pending
   items. Stores an error path in out and returns 0 or an error. */
s32 asn1_encode_item(Asn1EncodeCtx *ctx, Asn1Item *item, void **values, s32 *error_path) {
    extern s32 ber_begin_constructed(Asn1EncodeCtx *, s32, Asn1Item *);
    extern s32 typed_entry_list_append(Asn1EncodeCtx *, s32, s32, void *, s32);
    extern void ber_skip_element_tokens(u32 *, Asn1Item *);
    extern s32 asn1_path_append_index(s32, Asn1Item *, s32, s32, s32 *);
    extern void asn1_path_pop_component(s32 *);
    extern s32 ber_end_indefinite(Asn1EncodeCtx *);
    extern s32 ber_flush_pending(Asn1EncodeCtx *);
    s32 path;
    u32 entries;
    u32 depth;
    s32 element_index;
    s32 error;
    u32 flags;
    s32 tag;
    s32 type;
    s32 i;
    u32 d;
    s32 *value;

    *error_path = 0;
    element_index = -1;
    depth = ctx->depth;
    path = 0;
    do {
        flags = item->flags & ~0x200;
        if (item->handler != 0) {
            tag = item->flags & 0x1FF;
            error = item->handler(ctx, tag, 0, values[item->slot_index]);
            if (error != 0) {
                path = ctx->error_path;
                asn1_path_pop_component(&path);
                return asn1_path_append_index(error, item, path, -1, error_path);
            }
            if (depth < ctx->depth) {
                if (ctx->frames[ctx->depth - 1]->tag != 0x103) {
                    goto done;
                }
                ctx->depth--;
                error = ber_begin_constructed(ctx, tag, item);
                if (error != 0) {
                    return asn1_path_append_index(error, item, path, -1, error_path);
                }
                error = typed_entry_list_append(ctx, 0x103, 0, 0, 0);
                if (error != 0) {
                    return asn1_path_append_index(error, item, path, -1, error_path);
                }
                break;
            }
        } else {
            value = values[item->slot_index];
            if (value != 0) {
                error = typed_entry_list_append(ctx, 0x100, 0, (void *)value[0], value[1]);
                if (error != 0) {
                    return asn1_path_append_index(error, item, path, -1, error_path);
                }
                break;
            }
        }
        if (!(flags & 0x20)) {
            if (item->flags & 0x200) {
                return 0;
            }
            return asn1_path_append_index(0x809, item, path, -1, error_path);
        }
        if ((flags & 0xC0) && !(flags & 0x1000)) {
            error = ber_begin_constructed(ctx, flags & 0x1FF, item);
            if (error != 0) {
                return asn1_path_append_index(error, item, path, -1, error_path);
            }
            error = asn1_encode_item(ctx, item + 1, values, &path);
            if (error != 0) {
                return asn1_path_append_index(error, item, path, -1, error_path);
            }
            error = typed_entry_list_append(ctx, 0x103, 0, 0, 0);
            if (error != 0) {
                return asn1_path_append_index(error, item, path, -1, error_path);
            }
            break;
        }
        if (item[1].flags == 0x103) {
            if (item->flags & 0x200) {
                return 0;
            }
            return asn1_path_append_index(0x809, item, path, -1, error_path);
        }
        if (flags & 0x400) {
            if (item->handler == 0) {
                return asn1_path_append_index(0x804, item, path, -1, error_path);
            }
            type = flags & 0x1FF;
            error = ber_begin_constructed(ctx, type, item);
            if (error != 0) {
                return asn1_path_append_index(error, item, path, -1, error_path);
            }
            do {
                error = asn1_encode_item(ctx, item + 1, values, &path);
                element_index++;
                if (error != 0) {
                    return asn1_path_append_index(error, item, path, element_index, error_path);
                }
                d = ctx->depth;
                error = item->handler(ctx, type, 0, values[item->slot_index]);
                if (error != 0) {
                    path = ctx->error_path;
                    asn1_path_pop_component(&path);
                    return asn1_path_append_index(error, item, path, element_index, error_path);
                }
            } while (!(d < ctx->depth) || ctx->frames[ctx->depth - 1]->tag != 0x103);
            ctx->frames[ctx->depth - 1]->length = (flags == 0x431 || (flags & 0x3020) == 0x3020) ? (s32)(ber_constructed_marker + 1) : 0;
            break;
        }
        if (flags - 0x30 < 2 || (flags & 0x1000)) {
            error = ber_begin_constructed(ctx, flags & 0x1FF, item);
            if (error != 0) {
                return asn1_path_append_index(error, item, path, -1, error_path);
            }
            for (i = 1; item[i].flags != 0x103; i += entries) {
                error = asn1_encode_item(ctx, &item[i], values, &path);
                if (error != 0) {
                    return asn1_path_append_index(error, item, path, -1, error_path);
                }
                ber_skip_element_tokens(&entries, &item[i]);
            }
            error = typed_entry_list_append(ctx, 0x103, 0, (flags == 0x31 || (flags & 0x3020) == 0x3020) ? ber_constructed_marker + 1 : 0, 0);
            if (error != 0) {
                return asn1_path_append_index(error, item, path, -1, error_path);
            }
            break;
        }
    } while (0);
done:
    if (depth == 0) {
        if (ctx->depth != 0 && ctx->frames[ctx->depth - 1]->tag == 0x103) {
            error = ber_end_indefinite(ctx);
            if (error != 0) {
                return asn1_path_append_index(error, item, path, -1, error_path);
            }
        }
        error = ber_flush_pending(ctx);
        if (error != 0) {
            return asn1_path_append_index(error, item, path, -1, error_path);
        }
    }
    return 0;
}

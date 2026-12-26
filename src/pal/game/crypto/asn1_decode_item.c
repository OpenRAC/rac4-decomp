/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050F5B8. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 *data;
    u32 length;
} BerContent;

typedef struct {
    s32 tag;
    s32 f4;
    s32 context;
    BerContent pr;
    s32 encoding;
    s32 encoding_length;
    s32 error_path;
} Asn1Value;

typedef struct {
    s32 flags;
    s32 (*handler)(Asn1Value *, void *);
    s32 f8;
    s32 slot_index;
    char *name;
} Asn1Item;

typedef struct BerStream {
    s32 (**vt)(struct BerStream *, s32 *, s32 *);
    u8 *buffer;
    s32 f8;
    s32 fC;
    s32 filled;
    s32 position;
} BerStream;

extern s32 asn1_item_is_streamed(Asn1Item *);
extern s32 func_0040D948(s32 *, s32 *, s32 *, BerContent *, s32, s32);
extern s32 ber_stream_grow(BerStream *, s32 *, s32 *, s32);
extern s32 asn1_path_append_index(s32, Asn1Item *, s32, s32, s32 *);
extern void ber_skip_element_tokens(u32 *, Asn1Item *);
extern s32 ber_indefinite_length_scan(s32 *, s32, s32);
extern void asn1_path_pop_component(s32 *);
extern s32 asn1_decode_chunked_string(s32 *, Asn1Item *, void **, s32, s32, BerStream *, s32, BerContent *, s32 *);
extern s32 lib_strlen(char *);
extern void *lib_malloc(s32);
extern void lib_strcpy_forward(void *, char *);
extern u8 asn1_skip_slot_marker[];

/* Decodes the value described by an item table entry from BER data, or from a stream, recursing
   into its child items, and hands each tagged value to its handler or slot. Stores the bytes
   used and an error path; returns 0 or an error code. */
s32 asn1_decode_item(Asn1Item *item, s32 context, s32 data, s32 available, BerStream *stream, s32 *used, void **slots, s32 *error_path)
{
    s32 flags;
    s32 content_offset;
    s32 error;
    s32 tag, tag_position, path, child_used, header_size, element_index;
    u32 child_entries;
    BerContent content;
    s32 single_child;
    s32 child;
    u32 consumed;
    s32 len;
    u32 i;
    s32 *slot;

    *error_path = 0;
    flags = item->flags & ~0x200;
    path = 0;
    content_offset = asn1_item_is_streamed(item);
    header_size = 0;
    element_index = -1;
    if (stream && (data == 0 || (item->flags & 0x8800))) {
        error = (*stream->vt)(stream, &data, &available);
        if (error != 0)
            return asn1_path_append_index(error, item, path, -1, error_path);
        if (func_0040D948(used, &tag, &tag_position, &content, data, available) && (item->flags & 0x8000)) {
            error = ber_stream_grow(stream, &data, &available, *used);
            if (error != 0)
                return asn1_path_append_index(error, item, path, -1, error_path);
        }
    }
    if (slots[item->slot_index] == asn1_skip_slot_marker) {
        *used = 0;
        return 0;
    }
    error = func_0040D948(used, &tag, &tag_position, &content, data, available);
    if (error != 0) {
        if (error == 0x800 && (flags & 0x800))
            return asn1_path_append_index(asn1_decode_chunked_string(used, item, slots, data, available, stream, tag, &content, &path), item, path, -1, error_path);
        if (content_offset == 0)
            return asn1_path_append_index(error, item, path, -1, error_path);
    }
    if (*used == 0)
        header_size = tag_position + 4;
    content_offset = (s32)content.data - data;
    if ((flags & 0x1FF) != 0x102) {
        if (tag != (flags & 0xFF)) {
            if ((flags & 0x4420) == 0x4420 && !(item[1].flags & 0x20) && tag == (flags & 0xDF)) {
                error = asn1_decode_item(&item[1], context, data, *used, stream, &child_used, slots, &path);
                if (error != 0)
                    return asn1_path_append_index(error, item, path, -1, error_path);
            } else {
                if (item->flags & 0x200) {
                    *used = 0;
                    return 0;
                }
                return asn1_path_append_index(0x807, item, path, -1, error_path);
            }
        }
        if (tag & 0x20) {
            ber_skip_element_tokens(&child_entries, item);
            for (i = 1; i < child_entries; i++) {
                if (item[i].flags != 0x103 && slots[item[i].slot_index] != 0)
                    break;
            }
            if (i >= child_entries) {
                if (*used == 0) {
                    error = ber_indefinite_length_scan(used, data, available);
                    if (error != 0)
                        return asn1_path_append_index(error, item, path, -1, error_path);
                    content.length = *used - header_size;
                }
            } else {
                if (*used == 0)
                    content.length = available - header_size;
                single_child = (flags & 0xC0) && !(flags & 0x1000);
                if (stream) {
                    content.data = stream->buffer;
                    stream->position += content_offset;
                    i = stream->position;
                } else
                    i = 0;
                consumed = 0;
                child = 1;
                while (single_child || (((flags & 0x400) ? (element_index++, 1) : item[child].flags != 0x103) && (*used == 0 ? (content.data[i] != 0 || content.data[i + 1] != 0) : consumed < content.length))) {
                    s32 remaining = stream ? stream->filled - stream->position : content.length - i;
                    error = asn1_decode_item(&item[child], context, (s32)content.data + i, remaining, stream, &child_used, slots, &path);
                    if (error != 0)
                        return asn1_path_append_index(error, item, path, element_index, error_path);
                    len = child_used;
                    if (stream) {
                        content.data = stream->buffer;
                        i = stream->position;
                    } else
                        i += len;
                    consumed += len;
                    if (single_child)
                        break;
                    if (!(flags & 0x400)) {
                        ber_skip_element_tokens(&child_entries, &item[child]);
                        child += child_entries;
                    }
                }
                if (*used == 0) {
                    if (stream) {
                        header_size = 2;
                        stream->position += header_size;
                    }
                    content.length = i;
                    *used = i + header_size;
                } else if (consumed != content.length)
                    return asn1_path_append_index(0x806, item, path, element_index, error_path);
                if (!single_child && !(flags & 0x400) && item[child].flags != 0x103) {
                    while (item[child].flags != 0x103) {
                        if (!(item[child].flags & 0x200) && slots[item[child].slot_index] != asn1_skip_slot_marker) {
                            if (item[child].name != 0) {
                                path = (s32)lib_malloc(lib_strlen(item[child].name) + 1);
                                if (path != 0)
                                    lib_strcpy_forward((void *)path, item[child].name);
                            }
                            return asn1_path_append_index(0x805, item, path, element_index, error_path);
                        }
                        ber_skip_element_tokens(&child_entries, &item[child]);
                        child += child_entries;
                    }
                }
            }
        }
    } else {
        if (*used == 0) {
            error = ber_indefinite_length_scan(used, data, available);
            if (error != 0)
                return asn1_path_append_index(error, item, path, -1, error_path);
            content.length = *used - header_size;
        }
    }
    slot = (s32 *)slots[item->slot_index];
    if (slot != 0) {
        if (item->handler != 0) {
            Asn1Value args;
            args.tag = tag;
            args.f4 = data + 1;
            args.context = context;
            args.encoding = data;
            args.encoding_length = *used;
            args.pr = content;
            args.error_path = 0;
            error = item->handler(&args, slot);
            path = args.error_path;
            asn1_path_pop_component(&path);
            if (error != 0)
                return asn1_path_append_index(error, item, path, element_index, error_path);
            if (stream && (!(item->flags & 0x20) || item[1].flags == 0x103))
                stream->position += *used;
        } else {
            *slot = data;
            ((s32 *)slots[item->slot_index])[1] = *used;
            if (stream)
                stream->position += *used;
        }
    }
    if (item->flags & 0x8000) {
        data += *used;
        error = (*stream->vt)(stream, &data, &available);
        if (error != 0)
            return error;
    }
    return 0;
}

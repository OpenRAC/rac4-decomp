/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x64];
    void (*md5)(u32 data, u32 size, u8 *out, s32 outSize);
    void (*sha1)(u32 data, u32 size, u8 *out);
    void (*md5Keyed)(u8 *key, u32 keySize, u32 data, u32 size, u8 *out, s32 outSize);
    void (*sha1Keyed)(u8 *key, u32 keySize, u32 data, u32 size, u8 *out);
} HashOps;

typedef struct {
    u8 pad0[3];
    u8 type;
    u32 id;
    u32 address;
    u8 data[0x1F4];
} Reply;

typedef struct {
    s32 handle;
    u32 data;
    s32 pad8[2];
} IopCopy;

extern HashOps *net_callbacks;
extern s32 D_00169558;
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern s32 dme_write_le32(u8 *, u32);
extern s32 dme_read_le32(u8 *, u32 *);
extern s32 net_count_intc_handlers(u32 *);
extern s32 net_count_live_threads(u32 *);
extern s32 func_01EC2DE8(u32 *);
extern s32 net_get_thread_info(u32, u8 *, u32, u32 *);
extern s32 net_read_iop_memory(u32, u32, IopCopy *);
extern s32 net_memcheck_free_reply(IopCopy *);
extern s32 net_load_embedded_iop_module(char *, u8 *, u32 *);
extern s32 net_memcheck_mask_instructions(u32, u32);
extern s32 net_link_queue_message(void *, s32, s32, void *, u32, s32);
extern void net_memcheck_delay(void);

/* A reply carries at most 499 bytes of memory. */
static inline u32 reply_size(u32 size)
{
    u32 count = 499;

    if (size < 499) {
        count = size;
    }
    return count;
}

/* Answers the server's question about this console's memory: a type byte, an id, an address, a size
 * and data of its own (a key, a text to look for or a module's name). By type the reply holds the
 * bytes themselves, their hash, the place of a text, counts of threads or facts about an IOP module.
 * The search of type 12 goes on at the second byte of the text after a mismatch, as on the disc.
 * Always returns 0. */
s32 net_session_handle_memory_query(void *session, s32 type, u8 *data, u32 len)
{
    Reply reply;
    IopCopy copy;
    u32 id;
    u32 address;
    u32 size;
    u32 value;
    u32 bytes;
    u8 *out;
    u8 *packet;
    u32 replyLen;
    u32 key;
    s32 strip;
    s32 kind;
    u32 i;
    u32 j;
    u32 match;

    strip = 0;
    if (len < 13) {
        return 0;
    }
    kind = *data++;
    len -= 13;
    dme_read_le32(data, &id);
    data += 4;
    dme_read_le32(data, &address);
    data += 4;
    dme_read_le32(data, &size);
    data += 4;
    packet = &reply.type;
    out = reply.data;
    *(u32 *)out = 16;
    replyLen = 9;
    key = 0;
    reply.id = id;
    reply.type = kind;
    reply.address = address;
    value = 0;
    switch (kind) {
    case 0:
        size = reply_size(size);
        *(u32 *)out = size;
        out += 4;
        libc_memcpy(out, (void *)address, size);
        replyLen += 4 + size;
        break;
    case 1:
        out += 4;
        net_callbacks->md5(address, size, out, 16);
        replyLen += 20;
        break;
    case 2:
        out += 4;
        net_callbacks->sha1(address, size, out);
        replyLen += 20;
        break;
    case 3:
        net_count_live_threads(&value);
        *(u32 *)out = value;
        replyLen += 4;
        break;
    case 4:
        func_01EC2DE8(&value);
        *(u32 *)out = value;
        replyLen += 4;
        break;
    case 5:
        out += 4;
        net_callbacks->md5Keyed(data, len, address, size, out, 16);
        replyLen += 20;
        break;
    case 6:
        out += 4;
        net_callbacks->sha1Keyed(data, len, address, size, out);
        replyLen += 20;
        break;
    case 7:
    default:
        *(u32 *)out = 0;
        replyLen += 4;
        break;
    case 8:
        *(u32 *)out = 4;
        out += 4;
        *(u32 *)out = (u32)&D_00169558;
        replyLen += 8;
        break;
    case 9:
        *(u32 *)out = 4;
        out += 4;
        *(u32 *)out = (u32)net_memcheck_delay;
        replyLen += 8;
        break;
    case 10:
        net_count_intc_handlers(&value);
        *(u32 *)out = value;
        replyLen += 4;
        break;
    case 11:
        net_get_thread_info(address, out + 4, 499, &value);
        *(u32 *)out = value;
        replyLen += 4 + value;
        break;
    case 12:
        *(u32 *)out = 4;
        out += 4;
        match = 0;
        for (i = 0, j = 0; i < size && j < len; i++, j++) {
            u32 place = address + i;

            if (*(u8 *)place != data[j]) {
                j = 0;
                match = 0;
            } else if (match == 0) {
                match = place;
            }
        }
        *(u32 *)out = match;
        replyLen += 8;
        break;
    case 13:
    copy_iop:
        size = reply_size(size);
        dme_write_le32(out, size);
        out += 4;
        net_read_iop_memory(address, size, &copy);
        bytes = copy.data;
        if (bytes != 0) {
            if (strip) {
                net_memcheck_mask_instructions(bytes, size);
                bytes = copy.data;
            }
            libc_memcpy(out, (void *)bytes, size);
            net_memcheck_free_reply(&copy);
        } else {
            libc_memset(out, 0, size);
        }
        replyLen += 4 + size;
        break;
    case 14:
    md5_iop:
        dme_write_le32(out, 16);
        out += 4;
        net_read_iop_memory(address, size, &copy);
        if (copy.data != 0) {
            if (strip) {
                net_memcheck_mask_instructions(copy.data, size);
            }
            net_callbacks->md5(copy.data, size, out, 16);
            net_memcheck_free_reply(&copy);
        } else {
            libc_memset(out, 0, 16);
        }
        replyLen += 20;
        break;
    case 15:
    sha1_iop:
        dme_write_le32(out, 16);
        out += 4;
        net_read_iop_memory(address, size, &copy);
        if (copy.data != 0) {
            if (strip) {
                net_memcheck_mask_instructions(copy.data, size);
            }
            net_callbacks->sha1(copy.data, size, out);
            net_memcheck_free_reply(&copy);
        } else {
            libc_memset(out, 0, 16);
        }
        replyLen += 20;
        break;
    case 16:
    md5_keyed_iop:
        dme_write_le32(out, 16);
        out += 4;
        replyLen += 4;
        net_read_iop_memory(address, size, &copy);
        if (copy.data != 0) {
            if (strip) {
                net_memcheck_mask_instructions(copy.data, size);
            }
            net_callbacks->md5Keyed(data + key, len - key, copy.data, size, out, 16);
            net_memcheck_free_reply(&copy);
        } else {
            libc_memset(out, 0, 16);
        }
        replyLen += 16;
        break;
    case 17:
    sha1_keyed_iop:
        dme_write_le32(out, 16);
        out += 4;
        replyLen += 4;
        net_read_iop_memory(address, size, &copy);
        if (copy.data != 0) {
            if (strip) {
                net_memcheck_mask_instructions(copy.data, size);
            }
            net_callbacks->sha1Keyed(data + key, len - key, copy.data, size, out);
            net_memcheck_free_reply(&copy);
        } else {
            libc_memset(out, 0, 16);
        }
        replyLen += 16;
        break;
    case 18:
        net_load_embedded_iop_module("4", data, &address);
        strip = 1;
        net_load_embedded_iop_module("5", data, &size);
        goto copy_iop;
    case 19:
        net_load_embedded_iop_module("4", data, &address);
        strip = 1;
        net_load_embedded_iop_module("5", data, &size);
        goto md5_iop;
    case 20:
        net_load_embedded_iop_module("4", data, &address);
        strip = 1;
        net_load_embedded_iop_module("5", data, &size);
        goto sha1_iop;
    case 21:
        net_load_embedded_iop_module("4", data, &address);
        net_load_embedded_iop_module("5", data, &size);
        while (data[key] != 0) {
            key++;
            if (key >= len) {
                libc_memset(out, 0, 16);
                replyLen += 16;
                break;
            }
        }
        key++;
        strip = 1;
        goto md5_keyed_iop;
    case 22:
        net_load_embedded_iop_module("4", data, &address);
        net_load_embedded_iop_module("5", data, &size);
        while (data[key] != 0) {
            key++;
            if (key >= len) {
                libc_memset(out, 0, 16);
                replyLen += 16;
                break;
            }
        }
        key++;
        strip = 1;
        goto sha1_keyed_iop;
    case 23:
        net_load_embedded_iop_module("3", NULL, &value);
        dme_write_le32(out, value);
        replyLen += 4;
        break;
    case 24:
        net_load_embedded_iop_module("4", data, &value);
        dme_write_le32(out, value);
        replyLen += 4;
        break;
    case 25:
        net_load_embedded_iop_module("5", data, &value);
        dme_write_le32(out, value);
        replyLen += 4;
        break;
    case 26:
        net_load_embedded_iop_module("2", NULL, &value);
        dme_write_le32(out, value);
        replyLen += 4;
        break;
    case 27:
        net_load_embedded_iop_module("0", NULL, &value);
        dme_write_le32(out, value);
        replyLen += 4;
        break;
    case 28:
        net_load_embedded_iop_module("1", NULL, &value);
        dme_write_le32(out, value);
        replyLen += 4;
        break;
    }
    net_link_queue_message(session, 29, 0xFFFF, packet, replyLen, 0);
    return 0;
}

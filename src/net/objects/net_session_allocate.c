/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 kind;
    s32 f4, session_index;
    void *id;
} NetLink;

typedef struct {
    s32 index;
    u32 mode;
    s32 ready;
    u8 padC[0x70];
    void *id;
    u8 pad80[0x14];
    NetLink *send;
    NetLink *receive;
    u8 pad9C[0x24];
} Stream;

extern u32 net_session_count;
extern Stream **net_session_table;
extern void *libc_memcpy(void *, const void *, u32);
extern s32 dme_heap_calloc(void *, u64);
extern s32 dme_heap_free(void *);
extern void *func_01EC3430(void);
extern NetLink *net_link_create(s32, u32, u32);
extern s32 net_session_grow_packet_buffer(u32);

/* Opens a stream of the given mode in the first free slot of the table, which grows by ten when it is full, and gives
 * its slot back in *out. */
s32 net_session_allocate(void **out, u32 mode, u32 sendSize, u32 receiveSize) {
    Stream **grown = NULL;
    Stream *stream;
    u32 slot = 0;
    u32 count;
    s32 error;

    if (mode >= 2) {
        return 2;
    }
    if (sendSize == 0) {
        return 2;
    }
    if (receiveSize == 0) {
        return 2;
    }

    if (net_session_count != 0) {
        for (; slot < net_session_count; slot++) {
            if (net_session_table[slot] == NULL) {
                break;
            }
        }
    } else {
        /* FAKEMATCH: slot is 0 already and the store leaves no code. With this arm GCC counts the jump over the loop as
         * the less likely way and keeps both tests of the table's size, as on the disc. */
        slot = 0;
    }
    if (slot == net_session_count) {
        count = slot + 10;
        grown = NULL;
        error = dme_heap_calloc(&grown, count * 4);
        if (error) {
            return error;
        }
        if (net_session_table) {
            libc_memcpy(grown, net_session_table, net_session_count * 4);
            dme_heap_free(&net_session_table);
        }
        net_session_count = count;
        net_session_table = grown;
    }
    error = dme_heap_calloc(&stream, sizeof(Stream));
    if (error) {
        return error;
    }
    net_session_table[slot] = stream;
    stream->index = slot;
    stream->mode = mode;
    stream->id = func_01EC3430();
    stream->ready = 0;
    if (mode == 1) {
        sendSize /= 2;
        receiveSize /= 2;
    }
    if (sendSize < 0x248) sendSize = 0x248;
    if (receiveSize < 0x248) receiveSize = 0x248;
    if (mode < 2) {
        NetLink *buffer = net_link_create(slot, sendSize, receiveSize);
        if (buffer == NULL) {
            return 0x64;
        }
        stream->send = buffer;
        buffer->kind = 0;
        buffer->id = stream->id;
    }
    if (mode == 1) {
        NetLink *buffer = net_link_create(slot, sendSize, receiveSize);
        if (buffer == NULL) {
            return 0x64;
        }
        stream->receive = buffer;
        buffer->kind = mode;
        buffer->id = stream->id;
    }
    error = net_session_grow_packet_buffer(sendSize);
    if (error) {
        return error;
    }
    error = net_session_grow_packet_buffer(receiveSize);
    if (error) {
        return error;
    }
    stream->ready = 1;
    *out = (void *)slot;
    return 0;
}

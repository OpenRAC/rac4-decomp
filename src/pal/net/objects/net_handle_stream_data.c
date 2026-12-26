/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    s32 first;
    u32 count;
} GroupRecord;

typedef void (*TransferCallback)(s32 group, u32 index, u8 *data, u32 size);

typedef struct {
    u8 pad00[0x170];
    TransferCallback *callbacks;
} TransferControl;

extern s32 *dme_runtime;
extern s32 net_client_record_get(s32 group, u32 index);
extern s32 dme_alloc_zeroed(u32 size);
extern void dme_free_slot(s32 *address);

struct TransferMessage {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 pad05;
    u16 f06;
    u8 pad08[2];
    u16 f0A;
    u8 data[0];
};

extern s32 dme_ring_init(NetTransferQueue *queue, s64 size, s32 address);
extern s32 dme_ring_consume(NetTransferQueue *queue, u32 offset);
extern s32 dme_ring_append(NetTransferQueue *queue, u8 *data, u32 size);
extern void *libc_memcpy(void *out, const void *in, u32 size);

/* Update the transfer record and notify its registered handler. */
s32 net_handle_stream_data(NetGroupIndexContext *group, s32 flags, s32 groupIndex, TransferMessage *message)
{
    NetStreamRecord *entry;
    s32 defaultGroup = 0x100;
    s32 count;
    s32 i;
    TransferCallback callback;
    u8 *payload;

    if (group == NULL)
        return -1;
    entry = net_stream_table_get(message->f00);
    if (entry == NULL)
        return message->f0A + 0xC;
    if (entry->f0 != 2) {
        if (message->f04 != 0) {
            entry->f10 = dme_alloc_zeroed(message->f06);
            if (entry->f10 == 0) {
                entry->f0 = 0;
                return message->f0A + 0xC;
            }
            if (dme_ring_init(&entry->queue, message->f06, entry->f10) != 0) {
                dme_free_slot(&entry->f10);
                return message->f0A + 0xC;
            }
            entry->data_end = entry->f10 + message->f06;
            entry->stream_type = message->f02;
            entry->has_no_target = message->f01;
            entry->f18 = entry->f10;
            entry->f1C = 0;
            entry->overwrite_oldest = message->f03;
            entry->is_buffered = message->f04;
            entry->close_pending = 0;
            entry->f20 = 90000;
            entry->last_receive_time = 0;
        }
        entry->f0 = 2;
        net_get_host_index(&defaultGroup, group);
        if (groupIndex != defaultGroup) {
            entry->owner_client = groupIndex;
        } else {
            for (i = 0; i < 0x100; ++i) {
                GroupRecord *range = (GroupRecord *)net_client_record_get((s32)group, i);
                if (range != NULL && (u32)(message->f00 - range->first) < range->count) {
                    entry->owner_client = i;
                    break;
                }
            }
        }
    }

    payload = message->data;
    if (message->f04 != 0) {
        NetTransferQueue *queue = &entry->queue;
        count = 0;
        if (dme_ring_free(queue, &count) == 0) {
            if (message->f03 != 0) {
                if (dme_ring_consume(queue, message->f0A - count) == 0) {
                    dme_ring_append(queue, payload, message->f0A);
                    dme_ring_normalize(queue, 1);
                    libc_memcpy((void *)entry->f10, (const void *)entry->queue.f10, entry->queue.f8);
                }
            } else if (count != 0) {
                u32 amount = message->f0A;
                if (amount >= (u32)count)
                    amount = count;
                count = amount;
                dme_ring_append(queue, payload, amount);
                libc_memcpy((void *)entry->f10, (const void *)entry->queue.f10, entry->queue.f8);
            }
        }
    }
    callback = ((TransferControl *)net_object_context)->callbacks[message->f02];
    if (callback != NULL)
        callback(groupIndex, message->f00, payload, message->f0A);
    entry->last_receive_time = dme_runtime[4];
    return message->f0A + 0xC;
}

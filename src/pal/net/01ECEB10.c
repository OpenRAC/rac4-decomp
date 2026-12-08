/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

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

extern s32 *D_00167EFC;
extern s32 func_01EC8EA8(s32 group, u32 index);
extern s32 func_01EA0668(u32 size);
extern void func_01EA06A8(s32 *address);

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

extern s32 func_01EA6C60(NetTransferQueue *queue, s64 size, s32 address);
extern s32 func_01EA7248(s32 *queue, s32 *out);
extern s32 func_01EA6D70(NetTransferQueue *queue, u32 offset);
extern s32 func_01EA6EC0(NetTransferQueue *queue, u8 *data, u32 size);
extern void *func_0011A370(void *out, const void *in, u32 size);

/* Update the transfer record and notify its registered handler. */
s32 func_01ECEB10(NetGroupIndexContext *group, s32 flags, s32 groupIndex, TransferMessage *message)
{
    Ent *entry;
    s32 defaultGroup = 0x100;
    u32 count;
    s32 i;
    TransferCallback callback;
    u8 *payload;

    if (group == NULL)
        return -1;
    entry = func_01EC9A28(message->f00);
    if (entry == NULL)
        return message->f0A + 0xC;
    if (entry->f0 != 2) {
        if (message->f04 != 0) {
            entry->f10 = func_01EA0668(message->f06);
            if (entry->f10 == 0) {
                entry->f0 = 0;
                return message->f0A + 0xC;
            }
            if (func_01EA6C60(&entry->queue, message->f06, entry->f10) != 0) {
                func_01EA06A8(&entry->f10);
                return message->f0A + 0xC;
            }
            entry->f14 = entry->f10 + message->f06;
            entry->f03 = message->f02;
            entry->f05 = message->f01;
            entry->f18 = entry->f10;
            entry->f1C = 0;
            entry->f01 = message->f03;
            entry->f02 = message->f04;
            entry->f04 = 0;
            entry->f20 = 90000;
            entry->f28 = 0;
        }
        entry->f0 = 2;
        func_01EC9B08(&defaultGroup, group);
        if (groupIndex != defaultGroup) {
            entry->f0C = groupIndex;
        } else {
            for (i = 0; i < 0x100; ++i) {
                GroupRecord *range = (GroupRecord *)func_01EC8EA8((s32)group, i);
                if (range != NULL && (u32)(message->f00 - range->first) < range->count) {
                    entry->f0C = i;
                    break;
                }
            }
        }
    }

    payload = message->data;
    if (message->f04 != 0) {
        NetTransferQueue *queue = &entry->queue;
        count = 0;
        if (func_01EA7248(&queue->f0, (s32 *)&count) == 0) {
            if (message->f03 != 0) {
                if (func_01EA6D70(queue, message->f0A - count) == 0) {
                    func_01EA6EC0(queue, payload, message->f0A);
                    func_01EA70B0(queue, 1);
                    func_0011A370((void *)entry->f10, (const void *)entry->queue.f10, entry->queue.f8);
                }
            } else if (count != 0) {
                u32 amount = message->f0A;
                if (amount >= count)
                    amount = count;
                count = amount;
                func_01EA6EC0(queue, payload, amount);
                func_0011A370((void *)entry->f10, (const void *)entry->queue.f10, entry->queue.f8);
            }
        }
    }
    callback = ((TransferControl *)D_00167F38)->callbacks[message->f02];
    if (callback != NULL)
        callback(groupIndex, message->f00, payload, message->f0A);
    entry->f28 = D_00167EFC[4];
    return message->f0A + 0xC;
}

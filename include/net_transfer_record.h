#ifndef RAC4_NET_TRANSFER_RECORD_H
#define RAC4_NET_TRANSFER_RECORD_H

#include "common.h"

/* The type tag is shared with the existing queue consumers. */
typedef struct Type1 {
    s32 f0;
    s32 write_index;
    s32 f8;
    s32 used;
    s32 f10;
    s32 scratch;
} NetTransferQueue;

typedef struct {
    u8 f0;
    u8 overwrite_oldest;
    u8 is_buffered;
    u8 stream_type;
    u8 close_pending;
    u8 has_no_target;
    u8 pad06[2];
    s32 target_client;
    s32 owner_client;
    s32 f10;
    s32 data_end;
    s32 f18;
    s32 f1C;
    s32 f20;
    s16 f24;
    s16 f26;
    s32 last_receive_time;
    NetTransferQueue queue;
} NetStreamRecord;

typedef struct {
    u8 pad00[0x404];
    s32 local_client;
    s32 host_client;
} NetGroupIndexContext;

typedef struct TransferMessage TransferMessage;

typedef struct {
    u8 pad00[0x100];
    u32 object_capacity;
    u8 pad104[8];
    u32 stream_capacity;
    u8 pad110[0xC];
    u32 stream_type_count;
    s32 f120;
    s32 ranges_assigned;
    s32 ready_sent;
    u8 *object_list;
    NetStreamRecord *streams;
    u8 pad134[4];
    NetGroupIndexContext *session;
    u8 pad13C[4];
    s32 join_callback;
    s32 join_callback_arg;
    s32 client_change_callback;
    s32 client_change_arg;
    s32 f150;
    s32 f154;
    u8 pad158[0x24];
    s32 *objects;
} NetTransferRecordTable;

extern u8 *D_00167F38;
extern NetTransferRecordTable D_001B7258;

NetStreamRecord *func_01EC9A08(u32 index);
NetStreamRecord *func_01EC9A28(u32 index);
s32 func_01EC9B08(s32 *out, NetGroupIndexContext *group);
s32 func_01EA6D00(NetTransferQueue *queue);
s32 func_01EA7248(NetTransferQueue *queue, s32 *out);
s32 func_01ECC410(s32 *out, u32 index);
void func_01EC4DF0(s32 handle);
s32 func_01ECED98(NetGroupIndexContext *group, s32 arg1, s32 arg2, u8 *message);
s32 func_01EA70B0(NetTransferQueue *queue, s32 state);
s32 func_01ECEB10(NetGroupIndexContext *group, s32 flags, s32 groupIndex, TransferMessage *message);
s32 func_01ECEB10__pal(NetGroupIndexContext *group, s32 flags, s32 groupIndex, TransferMessage *message);

#endif

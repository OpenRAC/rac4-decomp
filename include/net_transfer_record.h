#ifndef RAC4_NET_TRANSFER_RECORD_H
#define RAC4_NET_TRANSFER_RECORD_H

#include "common.h"

/* The type tag is shared with the existing queue consumers. */
typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} NetTransferQueue;

typedef struct {
    u8 f0;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 pad06[2];
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s16 f24;
    s16 f26;
    s32 f28;
    NetTransferQueue queue;
} Ent;

typedef struct {
    char pad[0x408];
    s32 f408;
} NetGroupIndexContext;

typedef struct TransferMessage TransferMessage;

extern u8 *D_00167F38;

Ent *func_01EC9A28(u32 index);
s32 func_01EC9B08(s32 *out, NetGroupIndexContext *group);
s32 func_01EA70B0(NetTransferQueue *queue, s32 state);
s32 func_01ECEB10(NetGroupIndexContext *group, s32 flags, s32 groupIndex, TransferMessage *message);

#endif

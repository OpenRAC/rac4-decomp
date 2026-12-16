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
    u8 pad00[0x404];
    s32 f404;
    s32 f408;
} NetGroupIndexContext;

typedef struct TransferMessage TransferMessage;

typedef struct {
    u8 pad00[0x100];
    u32 f100;
    u8 pad104[8];
    u32 f10C;
    u8 pad110[0xC];
    u32 f11C;
    s32 f120;
    s32 f124;
    s32 f128;
    u8 *f12C;
    Ent *f130;
    u8 pad134[4];
    NetGroupIndexContext *f138;
    u8 pad13C[4];
    s32 f140;
    s32 f144;
    s32 f148;
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x24];
    s32 *f17C;
} NetTransferRecordTable;

extern u8 *D_00167F38;
extern NetTransferRecordTable D_001B7258;

Ent *func_01EC9A08(u32 index);
Ent *func_01EC9A28(u32 index);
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

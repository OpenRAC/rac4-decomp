#ifndef RAC4_NET_TRANSFER_H
#define RAC4_NET_TRANSFER_H

#include "common.h"

typedef struct NetTransferRing NetTransferRing;

typedef struct {
    void *p;
    s32 n;
} NetTransferVector;

typedef struct {
    NetTransferVector v[8];
    s32 total;
    s32 count;
} NetTransferList;

s32 func_01E9B2D0(NetTransferRing *ring, s32 size, u8 **first, s32 *firstSize,
                  u8 **second, s32 *secondSize);
s32 func_01E9B460(s32 handle, u8 *first, u8 *second);
s32 func_01E9D828(void *request, s32 size, void *vectors);
s32 func_01EA2750(u8 *parameters);
s32 func_01EA2750__pal(u8 *parameters);

#endif

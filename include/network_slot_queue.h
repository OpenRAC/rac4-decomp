#ifndef RAC4_NETWORK_SLOT_QUEUE_H
#define RAC4_NETWORK_SLOT_QUEUE_H

#include "common.h"

struct Obj;

typedef struct NetworkSlotQueue {
    char pad00[4];
    s32 f4;
    s32 f8;
    char pad0C[0xC];
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
    s32 f30;
    char pad34[0x4C];
    struct Obj **f80;
    char pad84[0x1C];
    s32 fA0;
    char padA4[0x10];
    s32 fB4;
    s32 fB8;
    f32 fBC;
    char *fC0;
    s32 capacity;
    s32 current;
    void **slots;
    char padD0[8];
    s32 fD8;
    s32 fDC;
    s32 fE0;
    s32 fE4;
} NetworkSlotQueue;

char *func_01EF7C5C(NetworkSlotQueue *queue);
char *func_01EF7C5C__pal(NetworkSlotQueue *queue);

#endif

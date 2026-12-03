#ifndef DEFERRED_CALLBACK_QUEUE_H
#define DEFERRED_CALLBACK_QUEUE_H

#include "common.h"

typedef void (*DeferredCallback)(void *object, u8 mode);

typedef struct {
    DeferredCallback action;
    void *object;
    u8 mode;
} DeferredCallbackEntry;

enum { DEFERRED_CALLBACK_CAPACITY = 32 };

extern s32 D_00222380;
extern DeferredCallbackEntry D_00244F00[DEFERRED_CALLBACK_CAPACITY];

#endif

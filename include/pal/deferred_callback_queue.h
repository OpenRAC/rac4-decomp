#ifndef PAL_DEFERRED_CALLBACK_QUEUE_H
#define PAL_DEFERRED_CALLBACK_QUEUE_H

#include "common.h"

/* The PAL dispatcher at L00_005CC7C8 loads the stored byte with lbu.
 * The station callbacks save and forward the full argument without masking it. */
typedef void (*PalDeferredCallback)(void *object, s32 mode);

typedef struct {
    PalDeferredCallback action;
    void *object;
    u8 mode;
} PalDeferredCallbackEntry;

enum { PAL_DEFERRED_CALLBACK_CAPACITY = 32 };

extern s32 D_00222380;
extern PalDeferredCallbackEntry D_00244F00[PAL_DEFERRED_CALLBACK_CAPACITY];

s32 func_L01_005767F8(PalDeferredCallback action, void *object, s32 mode);
void func_L01_0046AFD8(void *object, s32 mode);
void func_L01_004971C0(void *object, s32 mode);
void func_L01_004B5A80(void *object, s32 mode);
void func_L01_004BAA40(void *object, s32 mode);

#endif

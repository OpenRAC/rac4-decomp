#ifndef PAL_L01_0046DD08_H
#define PAL_L01_0046DD08_H

#include "common.h"

typedef f32 (*PalObjectValueCallback)(void *object);
typedef s32 (*PalObjectReadyCallback)(void *object);

typedef struct {
    PalObjectValueCallback value;
    PalObjectReadyCallback ready;
} PalObjectQueryCallbacks;

typedef struct {
    PalObjectValueCallback get_progress;
} PalObjectProgressMethods;

typedef struct {
    u8 pad00[0xC];
    void *actor;
    const PalObjectProgressMethods *methods;
} PalObjectProgressState;

void *func_0046DD08(s32 objectClass, s32 selector, s32 size);
f32 func_L01_004CE3E0(void *object);
s32 func_L01_004D1040(void *object);

#endif

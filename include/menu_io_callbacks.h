#ifndef MENU_IO_CALLBACKS_H
#define MENU_IO_CALLBACKS_H

#include "common.h"

typedef s32 (*MenuIoHandler)(void *object, s32 bufferAddress, s32 length);

typedef struct {
    MenuIoHandler handlers[2];
} MenuIoCallbacks;

static inline s32 menuIoDispatch(void *object, u32 slot, s32 bufferAddress, s32 length)
{
    MenuIoCallbacks *callbacks = object;
    if (callbacks == NULL || callbacks->handlers[slot] == NULL) {
        return -1;
    }
    return callbacks->handlers[slot](object, bufferAddress, length);
}

#endif

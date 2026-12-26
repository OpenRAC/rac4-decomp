#ifndef RAC4_NETWORK_REGISTRY_CLEANUP_H
#define RAC4_NETWORK_REGISTRY_CLEANUP_H

#include "common.h"

typedef struct NetworkReleaseObject NetworkReleaseObject;

typedef struct {
    u8 pad00[8];
    void (*f8)(void *entry, s32 flags);
} NetworkRegistryVTable;

typedef struct {
    u8 pad00[0xB0];
    NetworkRegistryVTable *vtable;
} NetworkRegistryEntry;

typedef struct {
    void **xml_root;
    NetworkReleaseObject *f4;
    NetworkRegistryEntry *f8[256];
} NetworkCleanupTable;

typedef struct {
    u8 pad00[0x6358];
    NetworkCleanupTable *f6358;
    NetworkCleanupTable *f635C;
} NetworkRegistryContext;

void func_01EE38C4(void **entry);
void func_01EE4D48(NetworkReleaseObject *object);
void func_01EE99A0(NetworkRegistryContext *context);
void func_01EE99A0__pal(NetworkRegistryContext *context);
void func_01EE9A70(NetworkRegistryContext *context);

#endif

#ifndef RAC4_NET_REGISTRY_H
#define RAC4_NET_REGISTRY_H

#include "common.h"

typedef struct RegistryEntry {
    char *name;
    char *value;
} RegistryEntry;

const char *func_01F09C2C(const RegistryEntry *entry);
s32 func_01F09CAC(const RegistryEntry *entry, const char *name);
const char *func_01F0A0AC__pal(const RegistryEntry *entry, const char *name);

s32 func_01F0A2A0(const RegistryEntry *entry);

#endif

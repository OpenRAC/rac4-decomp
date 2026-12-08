#ifndef RAC4_NETWORK_REGISTRATION_H
#define RAC4_NETWORK_REGISTRATION_H

#include "common.h"

typedef struct NetworkRegistry NetworkRegistry;

typedef struct {
    u8 pad00[0xB4];
    NetworkRegistry *registry;
} NetworkRegistrantBC;

typedef struct {
    u8 pad00[0xF0];
    NetworkRegistry *registry;
} NetworkRegistrantC8;

void func_01EFEDC8(NetworkRegistry *registry, NetworkRegistrantBC *object);
void func_01EFEFC4(NetworkRegistry *registry, NetworkRegistrantC8 *object);

#endif

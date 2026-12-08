#ifndef RAC4_NETWORK_REGISTRATION_H
#define RAC4_NETWORK_REGISTRATION_H

#include "common.h"

typedef struct NetworkRegistry NetworkRegistry;

typedef struct {
    u8 pad00[0x18C];
    NetworkRegistry *registry;
} NetworkRegistrantB8;

typedef struct {
    u8 pad00[0xB4];
    NetworkRegistry *registry;
} NetworkRegistrantC0;

typedef struct {
    u8 pad00[0xB4];
    NetworkRegistry *registry;
} NetworkRegistrantBC;

typedef struct {
    u8 pad00[0x1B4];
    NetworkRegistry *registry;
} NetworkRegistrantC4;

typedef struct {
    u8 pad00[0xF0];
    NetworkRegistry *registry;
} NetworkRegistrantC8;

typedef struct {
    u8 pad00[0x17C];
    NetworkRegistry *registry;
} NetworkRegistrantCC;

void func_01EFED44(NetworkRegistry *registry, NetworkRegistrantB8 *object);
void func_01EFEE4C(NetworkRegistry *registry, NetworkRegistrantC0 *object);
void func_01EFEDC8(NetworkRegistry *registry, NetworkRegistrantBC *object);
void func_01EFEF40(NetworkRegistry *registry, NetworkRegistrantC4 *object);
void func_01EFEFC4(NetworkRegistry *registry, NetworkRegistrantC8 *object);
void func_01EFF048(NetworkRegistry *registry, NetworkRegistrantCC *object);

/* PAL-only definitions of the canonical registration routines. */
void func_01EFED44__pal(NetworkRegistry *registry, NetworkRegistrantB8 *object);
void func_01EFEE4C__pal(NetworkRegistry *registry, NetworkRegistrantC0 *object);
void func_01EFEF40__pal(NetworkRegistry *registry, NetworkRegistrantC4 *object);
void func_01EFF048__pal(NetworkRegistry *registry, NetworkRegistrantCC *object);

#endif

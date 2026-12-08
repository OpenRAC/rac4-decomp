/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "network_registration.h"

enum NetworkRegistrationList {
    NETWORK_LIST_BC,
    NETWORK_LIST_C4,
    NETWORK_LIST_C8,
    NETWORK_LIST_CC
};

struct NetworkRegistry {
    u8 pad00[0xBC];
    s32 registeredBC;
    u8 padC0[4];
    s32 registeredC4;
    s32 registeredC8;
    s32 registeredCC;
    u8 padD0[0x64E4 - 0xD0];
    void *entriesBC[64];
    u8 pad65E4[0x66E8 - 0x65E4];
    void *entriesC4[64];
    void *entriesC8[64];
    void *entriesCC[64];
};

extern char D_0019D9E8[];

static inline void register_network_object(NetworkRegistry *registry, void *object,
                                           enum NetworkRegistrationList list,
                                           s32 nullLine, s32 fullLine)
{
    s32 i;

    if (object == NULL)
        func_01F0C090(D_0019D9E8, nullLine);
    if (list == NETWORK_LIST_BC)
        i = registry->registeredBC;
    else if (list == NETWORK_LIST_C4)
        i = registry->registeredC4;
    else if (list == NETWORK_LIST_C8)
        i = registry->registeredC8;
    else
        i = registry->registeredCC;
    if (i >= 64) {
        func_01F0C090(D_0019D9E8, fullLine);
        return;
    }
    if (list == NETWORK_LIST_BC) {
        registry->entriesBC[i] = object;
        registry->registeredBC = i + 1;
    } else if (list == NETWORK_LIST_C4) {
        registry->entriesC4[i] = object;
        registry->registeredC4 = i + 1;
    } else if (list == NETWORK_LIST_C8) {
        registry->entriesC8[i] = object;
        registry->registeredC8 = i + 1;
    } else {
        registry->entriesCC[i] = object;
        registry->registeredCC = i + 1;
    }
}

/* Register an object with its network instance. */
void func_01EFEDC8(NetworkRegistry *registry, NetworkRegistrantBC *object)
{
    register_network_object(registry, object, NETWORK_LIST_BC, 0x104, 0x109);
}

/* Register an object with its network instance. */
void func_01EFEF40__pal(NetworkRegistry *registry, NetworkRegistrantC4 *object)
{
    register_network_object(registry, object, NETWORK_LIST_C4, 0x137, 0x13C);
}

/* Register an object with its network instance. */
void func_01EFEFC4(NetworkRegistry *registry, NetworkRegistrantC8 *object)
{
    register_network_object(registry, object, NETWORK_LIST_C8, 0x148, 0x14D);
}

/* Register an object with its network instance. */
void func_01EFF048__pal(NetworkRegistry *registry, NetworkRegistrantCC *object)
{
    register_network_object(registry, object, NETWORK_LIST_CC, 0x159, 0x15E);
}

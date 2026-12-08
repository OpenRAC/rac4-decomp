/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_diagnostic.h"
#include "network_registration.h"

struct NetworkRegistry {
    u8 pad00[0xBC];
    s32 registeredBC;
    u8 padC0[8];
    s32 registeredC8;
    u8 padCC[0x64E4 - 0xCC];
    void *entriesBC[64];
    u8 pad65E4[0x67E8 - 0x65E4];
    void *entriesC8[64];
};

extern char D_0019DA68[];

static inline void register_network_object(NetworkRegistry *registry, void *object,
                                           s32 useC8, s32 nullLine, s32 fullLine)
{
    s32 i;

    if (object == NULL)
        func_01F0C090(D_0019DA68, nullLine);
    i = useC8 ? registry->registeredC8 : registry->registeredBC;
    if (i >= 64) {
        func_01F0C090(D_0019DA68, fullLine);
        return;
    }
    if (useC8) {
        registry->entriesC8[i] = object;
        registry->registeredC8 = i + 1;
    } else {
        registry->entriesBC[i] = object;
        registry->registeredBC = i + 1;
    }
}

/* Register an object with its network instance. */
void func_01EFEDC8(NetworkRegistry *registry, NetworkRegistrantBC *object)
{
    register_network_object(registry, object, 0, 0x104, 0x109);
}

/* Register an object with its network instance. */
void func_01EFEFC4(NetworkRegistry *registry, NetworkRegistrantC8 *object)
{
    register_network_object(registry, object, 1, 0x148, 0x14D);
}

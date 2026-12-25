#include "common.h"
#include "names/net.h"
typedef struct __attribute__((packed)) { unsigned char a[2]; unsigned char b; unsigned char c; unsigned short d; unsigned char e[2]; unsigned int f; } Packet;
typedef struct { char pad[0x188]; void *entries; } Owner;
/* Stores the value from the message into the record of the group member it names. */
int net_group_on_member_value(Owner *session, int unused, Packet *message) {
    Packet packet = *message;
    char *groups = session->entries;
    if (groups) {
        unsigned int i = packet.b;
        void **members = *(void ***)(((char *)(((i << 1) + i) << 3) + (unsigned int)groups));
        *(unsigned int *)((char *)members[packet.d] + 0x48) = packet.f;
    }
    return 0;
}

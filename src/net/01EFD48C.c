/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "network_registration.h"

extern void *func_01EFCA14(s32, void *, void **);

void func_01EFD48C(NetworkRegistrantC0 *object, void *key, void **entries)
{
    NetworkRegistry *registry;

    registry = func_01EFCA14((s32)object, key, entries);
    object->registry = registry;
    if (registry != NULL)
        func_01EFEE4C(registry, object);
}

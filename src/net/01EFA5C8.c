/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "network_registration.h"

void *func_01EFA484(void *, void *, void **);

void func_01EFA5C8(NetworkRegistrantCC *object, void *key, void **entries)
{
    NetworkRegistry *registry;

    registry = func_01EFA484(object, key, entries);
    object->registry = registry;
    if (registry != NULL) {
        func_01EFF048(registry, object);
    }
}

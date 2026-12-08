/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "network_registration.h"

void *func_01EF7CD0(s32, s32 *, void **);

void func_01EF7DAC(NetworkRegistrantC8 *object, s32 *key, void **entries) {
    NetworkRegistry *registry;

    registry = func_01EF7CD0((s32)object, key, entries);
    object->registry = registry;
    if (registry != NULL) {
        func_01EFEFC4(registry, object);
    }
}

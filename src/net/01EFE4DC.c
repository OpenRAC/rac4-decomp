/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "network_diagnostic.h"
#include "network_registration.h"

extern void *func_01EFE388(s32, s32 *, void **);
extern char D_0019D938[];

void func_01EFE4DC(NetworkRegistrantB8 *object, s32 *key, void **entries)
{
    object->registry = func_01EFE388((s32)object, key, entries);
    if (object->registry == NULL)
        func_01F0C090(D_0019D938, 0xDD);
    func_01EFED44(object->registry, object);
}

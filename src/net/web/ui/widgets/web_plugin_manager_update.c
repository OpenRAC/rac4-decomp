/* cflags: @ee296 -O2 -G8 -falign-loops=1 -fno-schedule-insns */
#include "common.h"
#include "names/net.h"
typedef void (*Fn)(void *o, s32 a);
/* Calls a virtual method with arg on each of the registered objects (count at +0x28). */
void web_plugin_manager_update(char *registry, s32 arg)
{
    s32 i = 0;
    void **p;
    void *entry;
    void *f;
    if (*(s32 *)(registry + 0x28) > 0) {
        p = (void **)registry;
        do {
            entry = *p++;
            f = ((void **)entry)[0x18D];
            f = ((void **)f)[3];
            ((Fn)f)(entry, arg);
            i++;
        } while (i < *(s32 *)(registry + 0x28));
    }
}

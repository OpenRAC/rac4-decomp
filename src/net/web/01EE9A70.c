/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_registry_cleanup.h"
#include "names/net.h"

/* Releases the objects in the table and frees the two buffers. */
void func_01EE9A70(NetworkRegistryContext *arg0) {
    s32 off;
    s32 n = 0;
    char *tab;
    if (arg0->f6358->f8[0] != 0) {
        off = 0;
    loop:
        {
            NetworkRegistryEntry *obj = *(NetworkRegistryEntry **)((char *)arg0->f6358 + off + 8);
            obj->fB0->f8(obj, 3);
        }
        n++;
        tab = (char *)arg0->f6358->f8;
        *(NetworkRegistryEntry **)(tab + off) = 0;
        off += 4;
        if (n < 0x100 && *(NetworkRegistryEntry **)(tab + off) != 0) {
            goto loop;
        }
    }
    if (arg0->f6358->f0 != 0) {
        xml_node_free(arg0->f6358->f0);
        arg0->f6358->f0 = 0;
    }
    if (arg0->f6358->f4 != 0) {
        func_01EE4D48(arg0->f6358->f4);
        arg0->f6358->f4 = 0;
    }
}

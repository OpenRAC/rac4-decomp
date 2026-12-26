/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_registry_cleanup.h"
#include "names/net.h"

/* Releases the objects in the table and frees the two buffers. */
void web_page_release_pending_elements(NetworkRegistryContext *arg0) {
    s32 off;
    s32 n = 0;
    char *tab;
    if (arg0->f635C->f8[0] != 0) {
        off = 0;
    loop:
        {
            NetworkRegistryEntry *obj = *(NetworkRegistryEntry **)((char *)arg0->f635C + off + 8);
            obj->vtable->f8(obj, 3);
        }
        n++;
        tab = (char *)arg0->f635C->f8;
        *(NetworkRegistryEntry **)(tab + off) = 0;
        off += 4;
        if (n < 0x100 && *(NetworkRegistryEntry **)(tab + off) != 0) {
            goto loop;
        }
    }
    if (arg0->f635C->xml_root != 0) {
        xml_node_free(arg0->f635C->xml_root);
        arg0->f635C->xml_root = 0;
    }
    if (arg0->f635C->f4 != 0) {
        xml_document_free(arg0->f635C->f4);
        arg0->f635C->f4 = 0;
    }
}

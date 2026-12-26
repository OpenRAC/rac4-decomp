/* cflags: @ee296 -Os -G0 */
#include "network_registry_cleanup.h"
#include "names/net.h"
#include "names/resident_data.h"

struct NetworkReleaseObject { void *f0; s32 f4; char _p8[8]; void (*f10)(s32); void *f14; char _p18[0x28]; void *f40; };
extern void (*xml_free_func)(void *);
extern void xml_pool_destroy(void *);
/* Releases an XML parser: runs its release callback, frees its two buffers and then the parser
   itself, through its memory pool when it has one. */
void xml_document_free(NetworkReleaseObject *document) {
    if (document->f10 != 0) {
        document->f10(document->f4);
    }
    if (document->f14 != 0) {
        xml_free_func(document->f14);
    }
    if (document->f40 != 0) {
        xml_free_func(document->f40);
    }
    if (document->f0 != 0) {
        xml_pool_destroy(document->f0);
        return;
    }
    xml_free_func(document);
}

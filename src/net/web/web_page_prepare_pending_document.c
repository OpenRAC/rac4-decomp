/* cflags: -mno-split-addresses */
#include "network_registry_cleanup.h"
#include "names/net.h"

s32 web_page_create_document(s32);

/* Runs `web_page_release_pending_elements` on the page and creates the pending list's document. */
void web_page_prepare_pending_document(s32 page) {
    web_page_release_pending_elements((NetworkRegistryContext *)(u32)page);
    web_page_create_document(page);
}

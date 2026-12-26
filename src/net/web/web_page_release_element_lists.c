/* cflags: -mno-split-addresses */
#include "network_registry_cleanup.h"
#include "names/net.h"


/* Runs `web_page_release_pending_elements` and `web_page_release_shown_elements` on the page, probably clearing both element lists. */
void web_page_release_element_lists(s32 page) {
    web_page_release_pending_elements((NetworkRegistryContext *)(u32)page);
    web_page_release_shown_elements((NetworkRegistryContext *)(u32)page);
}

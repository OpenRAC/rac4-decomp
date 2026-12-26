/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

#include "network_registry_cleanup.h"
#include "names/net.h"

typedef struct HttpConnection HttpConnection;

typedef struct {
    u8 pad00[0x18];
    void (*release)(HttpConnection *, s32);
} NetTransportMethods;

struct HttpConnection {
    NetTransportMethods *methods;
};

typedef struct {
    u8 pad00[0x3A38];
    NetworkReleaseObject *attachment;
    u8 pad3A3C[0x5B20 - 0x3A3C];
    HttpConnection *transport;
} WebPage;

extern void web_page_reset(s32, s32);
extern void web_page_release_element_lists(s32);
extern s32 ssl_shutdown(void);

/* Shuts a page down: resets it, frees its attached document and releases its transport. */
void web_page_shutdown(WebPage *page)
{
    NetworkReleaseObject *attachment;
    HttpConnection *transport;

    web_page_reset((s32)page, 0);
    web_page_release_element_lists((s32)page);

    attachment = page->attachment;
    if (attachment != NULL) {
        xml_document_free(attachment);
        page->attachment = NULL;
    }

    transport = page->transport;
    if (transport != NULL) {
        transport->methods->release(transport, 0);
        page->transport = NULL;
    }
    ssl_shutdown();
}

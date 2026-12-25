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

extern void func_01EE66B0(s32, s32);
extern void func_01EE9B40(s32);
extern s32 ssl_shutdown(void);

/* Shuts a page down: resets it, frees its attached document and releases its transport. */
void func_01EE676C(WebPage *page)
{
    NetworkReleaseObject *attachment;
    HttpConnection *transport;

    func_01EE66B0((s32)page, 0);
    func_01EE9B40((s32)page);

    attachment = page->attachment;
    if (attachment != NULL) {
        func_01EE4D48(attachment);
        page->attachment = NULL;
    }

    transport = page->transport;
    if (transport != NULL) {
        transport->methods->release(transport, 0);
        page->transport = NULL;
    }
    ssl_shutdown();
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

#include "network_registry_cleanup.h"

typedef struct NetTransport NetTransport;

typedef struct {
    u8 pad00[0x18];
    void (*release)(NetTransport *, s32);
} NetTransportMethods;

struct NetTransport {
    NetTransportMethods *methods;
};

typedef struct {
    u8 pad00[0x3A38];
    NetworkReleaseObject *attachment;
    u8 pad3A3C[0x5B20 - 0x3A3C];
    NetTransport *transport;
} NetAttachmentContext;

extern void func_01EE66B0(s32, s32);
extern void func_01EE9B40(s32);
extern s32 func_01EDFAE8(void);

void func_01EE676C(NetAttachmentContext *context)
{
    NetworkReleaseObject *attachment;
    NetTransport *transport;

    func_01EE66B0((s32)context, 0);
    func_01EE9B40((s32)context);

    attachment = context->attachment;
    if (attachment != NULL) {
        func_01EE4D48(attachment);
        context->attachment = NULL;
    }

    transport = context->transport;
    if (transport != NULL) {
        transport->methods->release(transport, 0);
        context->transport = NULL;
    }
    func_01EDFAE8();
}

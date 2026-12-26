/* cflags: @ee29 -O2 -G0 */
#include "menu_packet_parser.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef void (*EventCallback)(void *);
typedef void (*EventNotification)(s32, s32, s32 *, s32, u64, s32);

typedef struct {
    u8 pad00[0x04];
    EventCallback f04;
    u8 pad08[0x18 - 0x08];
    EventCallback f18;
    u8 pad1C[0x40 - 0x1C];
    EventCallback f40;
    u8 pad44[0x50 - 0x44];
    MenuPacketParser f50;
    u8 pad54[0x70 - 0x54];
    EventCallback f70;
    u8 pad74[0x7C - 0x74];
    s32 (*f7C)(void *, s32);
    u8 pad80[0x84 - 0x80];
    void (*f84)(void *, u32, s32, EventNotification);
    EventCallback f88;
    EventCallback f8C;
    u8 pad90[0xCC - 0x90];
    EventCallback fCC;
    u8 padD0[0xD8 - 0xD0];
    EventCallback fD8;
} EventCallbacks;

extern EventCallbacks ssl_cert_event_callbacks;
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);

#define REPORT_UNREGISTERED_CALLBACK(code) func_L00_004F89C8(26, (code), 14, NULL, 0)

/* Frees a certificate through the installed certificate method. */
void ssl_dispatch_cert_free(void *object)
{
    if (ssl_cert_event_callbacks.f04 != NULL) {
        ssl_cert_event_callbacks.f04(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x70);
    }
}

/* Takes a reference on a certificate through the installed certificate method. */
void ssl_dispatch_cert_retain(void *certificate)
{
    if (ssl_cert_event_callbacks.f18 != NULL) {
        ssl_cert_event_callbacks.f18(certificate);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x88);
    }
}

/* Frees a certificate name through the installed certificate method. */
void ssl_dispatch_name_free(void *name)
{
    if (ssl_cert_event_callbacks.f40 != NULL) {
        ssl_cert_event_callbacks.f40(name);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x7C);
    }
}

/* Initializes a store context through the installed certificate method. */
void ssl_dispatch_store_ctx_init(void *object, u32 value, s32 argument, EventNotification notify)
{
    if (ssl_cert_event_callbacks.f84 != NULL) {
        ssl_cert_event_callbacks.f84(object, value, argument, notify);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x8F);
    }
}

/* Frees a store context through the installed certificate method. */
void ssl_dispatch_store_ctx_free(void *object)
{
    if (ssl_cert_event_callbacks.f88 != NULL) {
        ssl_cert_event_callbacks.f88(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x98);
    }
}

/* Cleans up a store context through the installed certificate method. */
void ssl_dispatch_store_ctx_cleanup(void *object)
{
    if (ssl_cert_event_callbacks.f8C != NULL) {
        ssl_cert_event_callbacks.f8C(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x89);
    }
}

/* Frees a key through the installed certificate method. */
void ssl_dispatch_key_free(void *object)
{
    if (ssl_cert_event_callbacks.fCC != NULL) {
        ssl_cert_event_callbacks.fCC(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x86);
    }
}

/* Takes a reference on a key through the installed certificate method. */
void ssl_dispatch_key_retain(void *object)
{
    if (ssl_cert_event_callbacks.fD8 != NULL) {
        ssl_cert_event_callbacks.fD8(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x88);
    }
}

/* Frees a certificate store through the installed certificate method. */
void ssl_dispatch_store_free(void *object)
{
    if (ssl_cert_event_callbacks.f70 != NULL) {
        ssl_cert_event_callbacks.f70(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x92);
    }
}

/* Calls the installed store verification method and returns its result, or 0 when none is
   installed. */
s32 ssl_dispatch_store_verify(void *object, s32 value)
{
    if (ssl_cert_event_callbacks.f7C == NULL) {
        return 0;
    }
    return ssl_cert_event_callbacks.f7C(object, value);
}

MenuPacketParseObject *ssl_dispatch_name_decode(MenuPacketParseObject **object, s32 *cursor, s64 length)
{
    if (ssl_cert_event_callbacks.f50 == NULL) {
        REPORT_UNREGISTERED_CALLBACK(0x7D);
        return NULL;
    }
    return ssl_cert_event_callbacks.f50(object, cursor, length);
}

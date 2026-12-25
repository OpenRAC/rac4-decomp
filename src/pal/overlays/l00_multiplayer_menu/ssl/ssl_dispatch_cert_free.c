/* cflags: @ee29 -O2 -G0 */
#include "menu_packet_parser.h"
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

extern EventCallbacks D_00466800;
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

#define REPORT_UNREGISTERED_CALLBACK(code) func_L00_004F89C8(26, (code), 14, NULL, 0)

/* Frees a certificate through the installed certificate method. */
void func_L00_004F7EA0(void *object)
{
    if (D_00466800.f04 != NULL) {
        D_00466800.f04(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x70);
    }
}

/* Takes a reference on a certificate through the installed certificate method. */
void func_L00_004F7FC0(void *certificate)
{
    if (D_00466800.f18 != NULL) {
        D_00466800.f18(certificate);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x88);
    }
}

/* Frees a certificate name through the installed certificate method. */
void ssl_dispatch_name_free(void *name)
{
    if (D_00466800.f40 != NULL) {
        D_00466800.f40(name);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x7C);
    }
}

/* Initializes a store context through the installed certificate method. */
void ssl_dispatch_store_ctx_init(void *object, u32 value, s32 argument, EventNotification notify)
{
    if (D_00466800.f84 != NULL) {
        D_00466800.f84(object, value, argument, notify);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x8F);
    }
}

/* Frees a store context through the installed certificate method. */
void ssl_dispatch_store_ctx_free(void *object)
{
    if (D_00466800.f88 != NULL) {
        D_00466800.f88(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x98);
    }
}

/* Cleans up a store context through the installed certificate method. */
void ssl_dispatch_store_ctx_cleanup(void *object)
{
    if (D_00466800.f8C != NULL) {
        D_00466800.f8C(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x89);
    }
}

/* Frees a key through the installed certificate method. */
void func_L00_004F8720(void *object)
{
    if (D_00466800.fCC != NULL) {
        D_00466800.fCC(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x86);
    }
}

/* Takes a reference on a key through the installed certificate method. */
void func_L00_004F87B0(void *object)
{
    if (D_00466800.fD8 != NULL) {
        D_00466800.fD8(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x88);
    }
}

/* Frees a certificate store through the installed certificate method. */
void func_L00_004F83D8(void *object)
{
    if (D_00466800.f70 != NULL) {
        D_00466800.f70(object);
    } else {
        REPORT_UNREGISTERED_CALLBACK(0x92);
    }
}

/* Calls the installed store verification method and returns its result, or 0 when none is
   installed. */
s32 func_L00_004F8420(void *object, s32 value)
{
    if (D_00466800.f7C == NULL) {
        return 0;
    }
    return D_00466800.f7C(object, value);
}

MenuPacketParseObject *func_L00_004F81B8(MenuPacketParseObject **object, s32 *cursor, s64 length)
{
    if (D_00466800.f50 == NULL) {
        REPORT_UNREGISTERED_CALLBACK(0x7D);
        return NULL;
    }
    return D_00466800.f50(object, cursor, length);
}

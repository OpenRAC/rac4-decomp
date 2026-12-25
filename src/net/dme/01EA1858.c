/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef enum { NET_MODE_1 = 1, NET_MODE_2 = 2 } NetMode;
typedef struct { s32 words[18]; } NetOptions;

typedef struct {
    s32 f0;
    NetAddressBytes f4;
    s32 fC;
    NetOptions f10;
    u8 *f58;
    u8 *f5C;
    NetMode f60;
    s32 f64;
    s32 f68;
} NetConfig;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8[1];
} NetResult;

typedef struct {
    s32 f0;
    u8 pad4[0x38];
    NetMode f3C;
    NetAddressBytes f40;
    NetOptions f48;
} NetState;

typedef struct {
    u8 pad0[0x84];
    s32 f84;
} NetDriver;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(void);
    u8 pad50[0xA0];
    s32 (*fF0)(void);
    u8 padF4[0x1C];
    s32 f110, f114, f118, f11C, f120;
} NetPrimary;

typedef struct {
    u8 pad0[0xC];
    char *(*fC)(u8 *);
} NetCrypto;

typedef struct {
    u8 pad0[0x184];
    u8 f184[0x80];
} NetKeys;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0xC];
} NetSlot;

typedef struct { s32 f0, f4, f8, fC; } NetStamp;

extern NetState *dme_runtime;
extern NetCrypto *net_session_api;
extern NetPrimary *net_object_context;
extern void *net_transport_api;
extern NetDriver *D_00167F40;
extern s32 D_00167F58;
extern s32 dme_message_callback;
extern s32 dme_message_user;
extern s32 dme_discovery_active;
extern s32 D_00167F74;
extern NetKeys *dme_key_store;
extern void *net_callbacks;
extern char D_00195E10[];
extern s32 dme_connections[];
extern s32 D_001AF928[];
extern u8 D_001AFD40[];
extern u8 dme_discovery_probes[];
extern u8 D_001B1DA8[];
extern NetSlot D_001BB858[];

extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern s32 libc_printf(const char *, ...);
extern u64 func_01E9DD90(void *);
extern void dme_set_room_time(s32);
extern s32 func_01EA1D30(void);
extern s32 func_01EA5EC8(void);
extern u32 dme_random_word(void);
extern void dme_seed_random(s32);
extern s32 dme_dispatch_init(s32, u32, u32, s32);
extern s32 net_clock_get(NetStamp *);
extern s32 net_clock_start(void);

/* Starts the network client from a configuration: checks it, clears the tables, stores addresses and keys, and sets the drivers up. */
s32 func_01EA1858(NetConfig *config, NetResult *result) {
    NetStamp stamp;
    NetConfiguredAddressValue address;
    char *error;
    /* FAKEMATCH: the disc makes the 1 of result->f0 and the 1 that config->f0 is tested against separately. GCC's second cse pass joins
     * two equal constants across the call and keeps one in a saved register; one in a call-used register ends at the call. */
    register s32 begun __asm__("$3");
    s32 status;
    s32 i;

    if (result == NULL) {
        return 0x17;
    }
    if (config->fC == -1) {
        return 0x17;
    }
    net_clock_get(&stamp);
    dme_seed_random(stamp.f0);
    result->f4 = 0x12;
    begun = 1;
    result->f0 = begun;
    func_01E9DD90(result->f8);
    if (config == NULL) {
        result->f4 = 0x17;
        return 0x17;
    }
    if (config->f0 != 1) {
        result->f4 = 0x26;
        return 0x26;
    }
    if (config->f60 != NET_MODE_1 && config->f60 != NET_MODE_2) {
        result->f4 = 0x33;
        return 0x33;
    }
    if (D_00167F40 != NULL) {
        if (D_00167F40->f84 == 0) {
            if (config->f60 == NET_MODE_1) {
                D_00167F40->f84 = dme_random_word() % 1000 + 6000;
            } else if (config->f60 == NET_MODE_2) {
                D_00167F40->f84 = 0xE4A;
            }
        } else if (D_00167F40->f84 < 0x400 || D_00167F40->f84 > 0xFFFE) {
            result->f4 = 0x32;
            return 0x32;
        }
    }
    libc_memset(dme_connections, 0, 0x10);
    libc_memset(D_001AF928, 0, 0x400);
    dme_runtime->f0 = config->fC;
    dme_runtime->f3C = config->f60;
    dme_runtime->f40 = config->f4;
    dme_runtime->f48 = config->f10;
    dme_set_room_time(0);
    if (dme_dispatch_init(0x200, 0x100, 6, 0) != 0) {
        return 0x1E;
    }
    for (i = 126; i >= 0; i--) {
        D_001BB858[i].f10 = 0;
    }
    if (net_object_context != NULL) {
        net_object_context->f114 = 0;
        net_object_context->f118 = 1;
        net_object_context->f110 = 0;
        net_object_context->f11C = 0;
        net_object_context->f120 = 0;
        status = net_object_context->fF0();
        if (status != 0) {
            return status;
        }
    }
    func_01EA5EC8();
    if (net_object_context != NULL) {
        net_object_context->f4C();
    }
    libc_memset(D_001B1DA8, 0, 0x80);
    libc_memset(dme_key_store->f184, 0, 0x80);
    D_00167F74 = 0;
    if (config->f58 != NULL && *(s32 *)config->f58 != 0) {
        if (net_callbacks != NULL && config->f5C != NULL && *(s32 *)config->f5C != 0) {
            libc_memcpy(D_001B1DA8, config->f58, 0x80);
            libc_memcpy(dme_key_store->f184, config->f5C, 0x80);
            D_00167F74 = 1;
        } else {
            result->f4 = 0x12;
            return 0x12;
        }
    }
    if (net_session_api != NULL) {
        error = net_session_api->fC(config->f58);
        if (error != NULL) {
            libc_printf(D_00195E10, error);
            result->f4 = 0x12;
            return 0x12;
        }
    }
    result->f4 = 0;
    libc_memset(D_001AFD40, 0, 0x38);
    libc_memset(dme_discovery_probes, 0, 0x2000);
    dme_discovery_active = 0;
    dme_message_callback = config->f64;
    dme_message_user = config->f68;
    if (net_transport_api != NULL) {
        status = func_01EA1D30();
        if (status != 0) {
            return status;
        }
    }
    net_clock_start();
    D_00167F58 = 0;
    libc_memset(&D_001AF8F8, 0, 0x20);
    dme_local_address(&address);
    dme_default_address(&address);
    return 0;
}

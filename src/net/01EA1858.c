/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"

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

extern NetState *D_00167EFC;
extern NetCrypto *D_00167F2C;
extern NetPrimary *D_00167F38;
extern void *D_00167F3C;
extern NetDriver *D_00167F40;
extern s32 D_00167F58;
extern s32 D_00167F64;
extern s32 D_00167F68;
extern s32 D_00167F6C;
extern s32 D_00167F74;
extern NetKeys *D_0016819C;
extern void *D_001681A0;
extern char D_00195E10[];
extern s32 D_001AF918[];
extern s32 D_001AF928[];
extern u8 D_001AFD40[];
extern u8 D_001AFDA8[];
extern u8 D_001B1DA8[];
extern NetSlot D_001BB858[];

extern void *func_0011A370(void *, const void *, u32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_0011D5D8(const char *, ...);
extern u64 func_01E9DD90(void *);
extern void func_01EA0658(s32);
extern s32 func_01EA1D30(void);
extern s32 func_01EA5EC8(void);
extern u32 func_01EA9BC8(void);
extern void func_01EA9C80(s32);
extern s32 func_01EAA4C0(s32, u32, u32, s32);
extern s32 func_01EAB270(NetStamp *);
extern s32 func_01EAB3C0(void);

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
    func_01EAB270(&stamp);
    func_01EA9C80(stamp.f0);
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
                D_00167F40->f84 = func_01EA9BC8() % 1000 + 6000;
            } else if (config->f60 == NET_MODE_2) {
                D_00167F40->f84 = 0xE4A;
            }
        } else if (D_00167F40->f84 < 0x400 || D_00167F40->f84 > 0xFFFE) {
            result->f4 = 0x32;
            return 0x32;
        }
    }
    func_0011A518(D_001AF918, 0, 0x10);
    func_0011A518(D_001AF928, 0, 0x400);
    D_00167EFC->f0 = config->fC;
    D_00167EFC->f3C = config->f60;
    D_00167EFC->f40 = config->f4;
    D_00167EFC->f48 = config->f10;
    func_01EA0658(0);
    if (func_01EAA4C0(0x200, 0x100, 6, 0) != 0) {
        return 0x1E;
    }
    for (i = 126; i >= 0; i--) {
        D_001BB858[i].f10 = 0;
    }
    if (D_00167F38 != NULL) {
        D_00167F38->f114 = 0;
        D_00167F38->f118 = 1;
        D_00167F38->f110 = 0;
        D_00167F38->f11C = 0;
        D_00167F38->f120 = 0;
        status = D_00167F38->fF0();
        if (status != 0) {
            return status;
        }
    }
    func_01EA5EC8();
    if (D_00167F38 != NULL) {
        D_00167F38->f4C();
    }
    func_0011A518(D_001B1DA8, 0, 0x80);
    func_0011A518(D_0016819C->f184, 0, 0x80);
    D_00167F74 = 0;
    if (config->f58 != NULL && *(s32 *)config->f58 != 0) {
        if (D_001681A0 != NULL && config->f5C != NULL && *(s32 *)config->f5C != 0) {
            func_0011A370(D_001B1DA8, config->f58, 0x80);
            func_0011A370(D_0016819C->f184, config->f5C, 0x80);
            D_00167F74 = 1;
        } else {
            result->f4 = 0x12;
            return 0x12;
        }
    }
    if (D_00167F2C != NULL) {
        error = D_00167F2C->fC(config->f58);
        if (error != NULL) {
            func_0011D5D8(D_00195E10, error);
            result->f4 = 0x12;
            return 0x12;
        }
    }
    result->f4 = 0;
    func_0011A518(D_001AFD40, 0, 0x38);
    func_0011A518(D_001AFDA8, 0, 0x2000);
    D_00167F6C = 0;
    D_00167F64 = config->f64;
    D_00167F68 = config->f68;
    if (D_00167F3C != NULL) {
        status = func_01EA1D30();
        if (status != 0) {
            return status;
        }
    }
    func_01EAB3C0();
    D_00167F58 = 0;
    func_0011A518(&D_001AF8F8, 0, 0x20);
    func_01EA0218(&address);
    func_01EA02C8(&address);
    return 0;
}

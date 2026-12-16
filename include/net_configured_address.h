#ifndef RAC4_NET_CONFIGURED_ADDRESS_H
#define RAC4_NET_CONFIGURED_ADDRESS_H

#include "common.h"

typedef struct { s32 f0; s32 f4; } NetAddressWords;
typedef struct { u8 bytes[8]; } NetAddressBytes;
typedef union {
    NetAddressWords words __attribute__((packed));
    NetAddressBytes bytes;
    NetAddressWords value;
} NetConfiguredAddressValue;
typedef struct {
    s32 f0;
    NetConfiguredAddressValue f4;
    s32 fC;
} NetConfiguredAddress;
typedef struct { NetConfiguredAddress entries[2]; } NetConfiguredAddresses;
extern NetConfiguredAddresses D_001AF8F8;
s32 func_01EA8C38(u8 *out, NetAddressWords value);

typedef struct NetAddressSession NetAddressSession;
typedef struct NetAddressCompletionContext NetAddressCompletionContext;
typedef void (*NetAddressCompletion)(NetAddressSession *, s32, NetAddressWords, s32,
                                     NetAddressCompletionContext *);
typedef void (*NetAddressSocketCompletion)(s32, s32, s32, NetAddressWords, s32,
                                           NetAddressSession *);
typedef s32 (*NetAddressFormatter)(u8 *, NetAddressWords);
typedef s32 (*NetAddressPredicate)(NetAddressWords);
typedef s32 (*NetAddressWordReader)(s32 *);

s32 func_01EA0218(NetConfiguredAddressValue *address);
s32 func_01EA02C8(NetConfiguredAddressValue *address);
s32 func_01EA7D48(s32 *out);
s32 func_01EA8BA0(NetAddressWords value);
s32 func_01EB4DD0(NetAddressWords value);
s32 func_01EB5A28(s32 *out);

struct NetAddressSession {
    s32 f0;
    char pad4[0xC];
    s32 f10;
    char pad14[0x60];
    s32 f74;
    char pad78[0xC];
    s32 f84;
    char pad88[0x14];
    s32 f9C;
    char padA0[0x10];
    NetAddressCompletion fB0;
    NetAddressCompletionContext *fB4;
};

s32 func_01EB4E40(u8 *out, NetAddressWords value);
void func_01EC2228(s32 arg0, s32 status, s32 arg2, NetAddressWords value, s32 tag,
                  NetAddressSession *session);
void func_01EA5278(NetAddressSession *session, s32 status, NetAddressWords value, s32 tag,
                  NetAddressCompletionContext *context);
void func_01EA5278__pal(NetAddressSession *session, s32 status, NetAddressWords value, s32 tag,
                  NetAddressCompletionContext *context);

#endif

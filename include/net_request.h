#ifndef RAC4_NET_REQUEST_H
#define RAC4_NET_REQUEST_H

#include "common.h"

typedef struct {
    char text[0x18];
} RequestHeader;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 skip_next_reply;
} RequestRecord;

typedef void (*RequestCallback)(void *, s32);

extern s8 D_00169CE0[0x11];
extern s32 D_001BC948;
extern RequestCallback D_001BCB40;
extern RequestRecord D_001BD290;

s32 func_01ED78C8(s8 *, s32, RequestHeader *);
s32 func_01ED8278(u8 *, RequestCallback, s32);
s32 func_01EDEB28(char *, s32, s32, char *);

#endif

#ifndef RAC4_PAL_CLIENT_REQUEST_H
#define RAC4_PAL_CLIENT_REQUEST_H

#include "common.h"

extern s32 func_0011D5D8(const char *fmt, ...);
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_0012A718(void *client, s32 command, u32 mode, const void *send, s32 sendSize,
                       void *receive, s32 receiveSize, void (*complete)(void *), void *argument);

typedef struct {
    s32 result;
    s32 pad04[2];
    s32 value;
    u8 first;
    u8 second;
    u8 option;
    u8 pad13[0xD];
    s32 size;
    s32 pad24[3];
} Request;

extern Request *D_0016F95C;
extern s32 D_0016F964[];
extern s32 D_1B9300[];

#endif

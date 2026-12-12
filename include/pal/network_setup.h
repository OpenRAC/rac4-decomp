#ifndef RAC4_PAL_NETWORK_SETUP_H
#define RAC4_PAL_NETWORK_SETUP_H

#include "common.h"
#include "network_diagnostic.h"

typedef struct RequestHandler RequestHandler;
typedef struct {
    u8 pad00[0xC];
    s32 (*isReady)(RequestHandler *);
    const char *(*name)(RequestHandler *);
} RequestHandlerMethods;

struct RequestHandler {
    const RequestHandlerMethods *methods;
};

typedef struct {
    void *document;
    void *connection;
} ConfiguredSession;

typedef struct {
    u8 pad00[0x3A30];
    s32 active;
    void *alternateDocument;
    void *alternateConnection;
    u8 pad3A3C[4];
    s32 kind;
    u8 pad3A44[0x635C - 0x3A44];
    ConfiguredSession *configured;
} SetupSession;

extern char D_0019B460[];
extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE3A98(void *);
extern s32 func_01EE414C(void *);
extern s32 func_01EE4154(void *);
extern s32 func_01EE4AA0(void *, u8 *, s32, s32);
extern s32 func_01EE7904(s32, s32, u8 *, s32);
extern void func_01EE73DC(SetupSession *, void *, RequestHandler *, s32);

#endif

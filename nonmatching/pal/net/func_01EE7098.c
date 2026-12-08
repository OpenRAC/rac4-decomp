/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL near match. SIZE ours 448 / disc 456.
 *
 * This tested draft calls 01EE7904 with the three inputs its body consumes and reads the length returned in v0. The existing C owner declares void.
 * The setup path and final 01EE74F0 transfer have different placement. The closer four-argument sketch overstates the consumed interface and is omitted.
 * 3/18 checked references match at their offsets. 15/15 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EE7098 nonmatching/pal/net/func_01EE7098.c --diff
 */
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

extern char D_0019B4E0[];
extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EE3A98(void *);
extern s32 func_01EE414C(void *);
extern s32 func_01EE4154(void *);
extern s32 func_01EE4AA0(void *, u8 *, s32, s32);
extern s32 func_01EE7904(s32, s32, u8 *);
extern void func_01EE73DC(SetupSession *, void *, RequestHandler *, s32);

extern void func_01EE66B0(s32, s32);
extern void func_01EE9900(s32);
extern void func_01EE98B0(void *);
extern void func_01EE9B6C(u8 *);
extern void func_01EE74F0(SetupSession *);

/* Configure the main session and activate its request handler. */
void func_01EE7098(SetupSession *session, s32 kind, u8 *record, s32 length,
                   RequestHandler *handler, s32 refresh)
{
    const char *name;

    if (record == NULL)
        func_01F0C090(D_0019B4E0, 0x3DF);
    if (handler->methods->isReady(handler) != 0)
        func_01EE66B0((s32)session, 1);
    session->active = 1;
    if (kind != 0xC8 && session->kind != 1)
        length = func_01EE7904((s32)session, kind, record);

    func_01EE9900((s32)session);
    if (func_01EE4AA0(session->configured->connection, record, length, 1) != 0) {
        func_01EE414C(session->configured->connection);
        func_01EE4154(session->configured->connection);
        func_01F0C090(D_0019B4E0, 0x3FD);
        return;
    }
    name = (const char *)func_01EE3A98(session->configured->document);
    if (name == NULL || func_0011A8A0(handler->methods->name(handler), name) != 0) {
        func_01F0C090(D_0019B4E0, 0x406);
        return;
    }

    func_01EE73DC(session, session->configured->document, handler, 0);
    if (refresh != 0) {
        func_01EE98B0(session);
        func_01EE9B6C((u8 *)session);
    }
    func_01EE74F0(session);
}

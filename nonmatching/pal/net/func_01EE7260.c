/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL near match. BYTES 120/380 (50 words differ).
 *
 * This tested draft retains the three consumed inputs and result of 01EE7904. Its mapped C owner still declares void.
 * The result setup and final 01EE73DC sibling transfer shift the scratch and restore order. The closer four-argument sketch is omitted.
 * 7/15 checked references match at their offsets. 8/8 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EE7260 nonmatching/pal/net/func_01EE7260.c --diff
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

extern void func_01EE38C4(void **);
extern void func_01EE4CDC(void *);

/* Replace the alternate session's document and activate its handler. */
void func_01EE7260(SetupSession *session, s32 kind, u8 *record, s32 length,
                   RequestHandler *handler)
{
    const char *name;

    if (record == NULL)
        func_01F0C090(D_0019B4E0, 0x423);
    if (session->alternateDocument != NULL) {
        func_01EE38C4(session->alternateDocument);
        session->alternateDocument = NULL;
    }
    if (kind != 0xC8 && session->kind != 2)
        length = func_01EE7904((s32)session, kind, record);

    func_01EE4CDC(session->alternateConnection);
    if (func_01EE4AA0(session->alternateConnection, record, length, 1) != 0) {
        func_01EE414C(session->alternateConnection);
        func_01EE4154(session->alternateConnection);
        func_01F0C090(D_0019B4E0, 0x441);
        return;
    }

    name = (const char *)func_01EE3A98(session->alternateDocument);
    if (name == NULL || func_0011A8A0(handler->methods->name(handler), name) != 0) {
        func_01F0C090(D_0019B4E0, 0x44A);
        return;
    }
    func_01EE73DC(session, session->alternateDocument, handler, 0);
}

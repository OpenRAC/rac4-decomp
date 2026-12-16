/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

#include "pal/network_setup.h"

extern void func_01EE38C4(void **);
extern void func_01EE4CDC(void *);

/* Replace the alternate session's document and activate its handler. */
void func_01EE7260(SetupSession *session, s32 kind, u8 *record, s32 length, RequestHandler *handler)
{
    const char *name;

    if (record == NULL)
        func_01F0C090(D_0019B460, 0x423);
    if (session->alternateDocument != NULL) {
        func_01EE38C4(session->alternateDocument);
        session->alternateDocument = NULL;
    }
    if (kind != 0xC8 && session->kind != 2)
        length = func_01EE7904((s32)session, kind, record, length);

    func_01EE4CDC(session->alternateConnection);
    if (func_01EE4AA0(session->alternateConnection, record, length, 1) != 0) {
        func_01EE414C(session->alternateConnection);
        func_01EE4154(session->alternateConnection);
        func_01F0C090(D_0019B460, 0x441);
        return;
    }

    name = (const char *)func_01EE3A98(session->alternateDocument);
    if (name == NULL || func_0011A8A0(handler->methods->name(handler), name) != 0) {
        func_01F0C090(D_0019B460, 0x44A);
        return;
    }
    do {
        func_01EE73DC(session, session->alternateDocument, handler, 0);
    } while (0);
}

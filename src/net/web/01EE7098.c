/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

#include "pal/network_setup.h"
#include "names/core.h"
#include "names/net.h"

extern void func_01EE66B0(s32, s32);
extern void func_01EE9900(s32);
extern void func_01EE98B0(void *);
extern void func_01EE9B6C(u8 *);
extern void func_01EE74F0(SetupSession *);

/* Configure the main session and activate its request handler. */
void func_01EE7098(SetupSession *session, s32 kind, u8 *record, s32 length, RequestHandler *handler, s32 refresh)
{
    const char *name;

    if (record == NULL)
        assert_fail(D_0019B460, 0x3DF);
    if (handler->methods->isReady(handler) != 0)
        func_01EE66B0((s32)session, 1);
    session->active = 1;
    if (kind != 0xC8 && session->kind != 1)
        length = func_01EE7904((s32)session, kind, record, length);

    func_01EE9900((s32)session);
    if (func_01EE4AA0(session->configured->connection, record, length, 1) != 0) {
        xml_parser_position(session->configured->connection);
        xml_parser_line(session->configured->connection);
        assert_fail(D_0019B460, 0x3FD);
        return;
    }
    name = (const char *)xml_node_name(session->configured->document);
    if (name == NULL || libc_strcmp(handler->methods->name(handler), name) != 0) {
        assert_fail(D_0019B460, 0x406);
        return;
    }

    func_01EE73DC(session, session->configured->document, handler, 0);
    if (refresh != 0) {
        func_01EE98B0(session);
        func_01EE9B6C((u8 *)session);
    }
    do {
        func_01EE74F0(session);
    } while (0);
}

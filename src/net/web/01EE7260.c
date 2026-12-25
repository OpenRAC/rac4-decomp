/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

#include "pal/network_setup.h"
#include "names/core.h"
#include "names/net.h"

extern void xml_node_free(void **);
extern void func_01EE4CDC(void *);

/* Replace the alternate session's document and activate its handler. */
void func_01EE7260(SetupSession *session, s32 kind, u8 *record, s32 length, RequestHandler *handler)
{
    const char *name;

    if (record == NULL)
        assert_fail(D_0019B460, 0x423);
    if (session->alternateDocument != NULL) {
        xml_node_free(session->alternateDocument);
        session->alternateDocument = NULL;
    }
    if (kind != 0xC8 && session->kind != 2)
        length = func_01EE7904((s32)session, kind, record, length);

    func_01EE4CDC(session->alternateConnection);
    if (func_01EE4AA0(session->alternateConnection, record, length, 1) != 0) {
        xml_parser_position(session->alternateConnection);
        xml_parser_line(session->alternateConnection);
        assert_fail(D_0019B460, 0x441);
        return;
    }

    name = (const char *)xml_node_name(session->alternateDocument);
    if (name == NULL || libc_strcmp(handler->methods->name(handler), name) != 0) {
        assert_fail(D_0019B460, 0x44A);
        return;
    }
    do {
        func_01EE73DC(session, session->alternateDocument, handler, 0);
    } while (0);
}

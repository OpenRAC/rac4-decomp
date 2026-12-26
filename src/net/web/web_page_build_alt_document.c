/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

#include "pal/network_setup.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void xml_node_free(void **);
extern void xml_document_reset(void *);

/* Replace the alternate session's document and activate its handler. */
void web_page_build_alt_document(SetupSession *session, s32 kind, u8 *record, s32 length, RequestHandler *handler)
{
    const char *name;

    if (record == NULL)
        assert_fail(str_cpage_cpp, 0x423);
    if (session->alternateDocument != NULL) {
        xml_node_free(session->alternateDocument);
        session->alternateDocument = NULL;
    }
    if (kind != 0xC8 && session->kind != 2)
        length = web_page_build_error_html((s32)session, kind, record, length);

    xml_document_reset(session->alternateConnection);
    if (xml_parser_append_text(session->alternateConnection, record, length, 1) != 0) {
        xml_parser_position(session->alternateConnection);
        xml_parser_line(session->alternateConnection);
        assert_fail(str_cpage_cpp, 0x441);
        return;
    }

    name = (const char *)xml_node_name(session->alternateDocument);
    if (name == NULL || libc_strcmp(handler->methods->name(handler), name) != 0) {
        assert_fail(str_cpage_cpp, 0x44A);
        return;
    }
    do {
        web_page_visit_document_nodes(session, session->alternateDocument, handler, 0);
    } while (0);
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

#include "pal/network_setup.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void web_page_reset(s32, s32);
extern void web_page_prepare_pending_document(s32);
extern void web_page_swap_element_lists(void *);
extern void web_page_report_elements(u8 *);
extern void web_page_set_default_focus(SetupSession *);

/* Configure the main session and activate its request handler. */
void web_page_build_from_document(SetupSession *session, s32 kind, u8 *record, s32 length, RequestHandler *handler, s32 refresh)
{
    const char *name;

    if (record == NULL)
        assert_fail(str_cpage_cpp, 0x3DF);
    if (handler->methods->isReady(handler) != 0)
        web_page_reset((s32)session, 1);
    session->active = 1;
    if (kind != 0xC8 && session->kind != 1)
        length = web_page_build_error_html((s32)session, kind, record, length);

    web_page_prepare_pending_document((s32)session);
    if (xml_parser_append_text(session->configured->connection, record, length, 1) != 0) {
        xml_parser_position(session->configured->connection);
        xml_parser_line(session->configured->connection);
        assert_fail(str_cpage_cpp, 0x3FD);
        return;
    }
    name = (const char *)xml_node_name(session->configured->document);
    if (name == NULL || libc_strcmp(handler->methods->name(handler), name) != 0) {
        assert_fail(str_cpage_cpp, 0x406);
        return;
    }

    web_page_visit_document_nodes(session, session->configured->document, handler, 0);
    if (refresh != 0) {
        web_page_swap_element_lists(session);
        web_page_report_elements((u8 *)session);
    }
    do {
        web_page_set_default_focus(session);
    } while (0);
}

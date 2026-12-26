/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls -fno-gcse */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *xml_dom_parser_create(s32 *out);
extern void xml_document_reset(void *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 str_cpage_cpp[];

typedef struct PendingDocumentList {
    u8 pad0[4];
    void *document;
} PendingDocumentList;

typedef struct WebPage {
    u8 pad0[0x635C];
    PendingDocumentList *pending_documents;
} WebPage;

/* Creates and initializes the document of the pending list, asserting that it has none yet and
   that creation succeeds. */
void web_page_create_document(WebPage *page) {
    PendingDocumentList *list;
    void *document;

    list = page->pending_documents;
    list = list->document;
    if (list != 0) {
        assert_fail((char *)str_cpage_cpp, 0xA4E);
    }
    document = xml_dom_parser_create((s32 *)page->pending_documents);
    page->pending_documents->document = document;
    if (document == 0) {
        assert_fail((char *)str_cpage_cpp, 0xA52);
    }
    xml_document_reset(page->pending_documents->document);
}

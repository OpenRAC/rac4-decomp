/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls -fno-gcse */
#include "common.h"
#include "names/net.h"

extern void *xml_dom_parser_create(s32 *out);
extern void func_01EE4CDC(void *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 D_0019B460[];

typedef struct ElementList {
    u8 pad0[4];
    void *f4;
} ElementList;

typedef struct WebPage {
    u8 pad0[0x635C];
    ElementList *f635C;
} WebPage;

/* Creates and initializes the document of the pending list, asserting that it has none yet and
   that creation succeeds. */
void func_01EE992C(WebPage *page) {
    ElementList *list;
    void *document;

    list = page->f635C;
    list = list->f4;
    if (list != 0) {
        assert_fail((char *)D_0019B460, 0xA4E);
    }
    document = xml_dom_parser_create((s32 *)page->f635C);
    page->f635C->f4 = document;
    if (document == 0) {
        assert_fail((char *)D_0019B460, 0xA52);
    }
    func_01EE4CDC(page->f635C->f4);
}

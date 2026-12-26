/* cflags: @ee296 -Os -G0 -mno-split-addresses -falign-loops=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebPageView WebPageView;
typedef struct WebElementVtable WebElementVtable;

struct WebElementVtable {
    char _p0[0x3C];
    s32 (*get_value)(WebPageView *);
};

struct WebPageView {
    char _p0[0xA4];
    WebPageView *first_page;
    WebPageView *second_page;
    char _pAC[4];
    WebElementVtable *vtable;
    char _pB4[0x3A30 - 0xB4];
    s32 f3A30;
    char _p3A34[0x6358 - 0x3A34];
    char *element_list;
};

extern WebPageView *web_manager;
extern s32 str_svbrowser_cpp[];
extern s32 str_page_idtag[];

s32 libc_strncmp(char *, char *, s32);
s32 ui_widget_get_name(void *);
void assert_fail(void *, s32);

/* Returns the value of the first element of the input page whose name starts with the
   9-character prefix at `str_page_idtag`, or 0. */
s32 web_get_prefixed_element_value(void) {
    WebPageView *first_page;
    WebPageView *second_page;
    char **p;
    char **s0;
    char **s2;
    s32 i;
    s32 name;

    first_page = web_manager->first_page;
    if (first_page != NULL) {
        second_page = web_manager->second_page;
        if (second_page != NULL) {
            p = (char **)((second_page->f3A30 != 0 ? second_page->element_list : first_page->element_list) + 8);
            if (*p != NULL) {
                i = 0;
                s0 = p;
                s2 = s0;
                do {
                    name = ui_widget_get_name(*s0);
                    s0++;
                    if (name == 0) {
                        assert_fail(str_svbrowser_cpp, 0x71C);
                    }
                    if (libc_strncmp((char *)name, (char *)str_page_idtag, 9) == 0) {
                        return ((WebPageView *)*s2)->vtable->get_value((WebPageView *)*s2);
                    }
                    i++;
                    s2++;
                    if (i >= 0x100) {
                        break;
                    }
                } while (*s0 != NULL);
            }
        }
    }
    return 0;
}

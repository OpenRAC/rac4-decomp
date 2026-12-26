/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebElement WebElement;
typedef struct { char _p0[0x10]; s32 (*f10)(void *, s32); } Vt;
struct WebElement { char _p0[0x9C]; s32 selects_on_load; };
typedef struct { char _p0[0xD8]; Vt *vt; } Obj;
typedef struct { char _p0[8]; WebElement *items[0x100]; } List;
typedef struct { char _p0[0x5B1C]; s32 text_area; char _p5B20[0x838]; List *list; } WebPage;

extern void web_page_set_text_area(WebPage *arg0, WebElement *arg1);
extern void web_page_notify_factories_finished(WebPage *arg0);
extern void web_page_select_sole_text_area(WebPage *arg0);
extern void web_input_apply_mapping(Obj *arg0);
extern s32 web_get_manager(void);
extern Obj *web_get_input(void);
extern s32 web_get_prefixed_element_value(s32 arg0);
extern void assert_fail(u8 *arg0, s32 arg1);
extern u8 str_cpage_cpp[];

/* Finishes loading a page: records the first element's pending object, resets the input mapping
   when the page asks for it and notifies the factories. */
void web_page_finish_load(WebPage *page) {
    WebElement **p = page->list->items;
    s32 i;
    s32 temp;
    Obj *input;

    if (p == NULL) {
        assert_fail(str_cpage_cpp, 0x933);
    }
    i = 0;
loop:
    if (i >= 0x100) goto done;
    i++;
    {
        WebElement *element = *p++;
        if (element == NULL) goto done;
        if (page->text_area) goto loop;
        if (element->selects_on_load) web_page_set_text_area(page, element);
    }
    goto loop;
done:
    temp = web_get_prefixed_element_value(web_get_manager());
    input = web_get_input();
    if (input->vt->f10(input, temp) == 0) {
        web_input_apply_mapping(web_get_input());
    }
    web_page_select_sole_text_area(page);
    web_page_notify_factories_finished(page);
}

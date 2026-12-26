/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct WebElement WebElement;
typedef struct VTable VTable;

struct VTable {
    char pad[0x18];
    void (*func_18)(WebElement *, s32);
    int pad1;
    s32 (*func_20)(WebElement *);
    int pad3;
    s32 (*func_28)(WebElement *);
};

struct WebElement {
    char pad[0xB0];
    VTable *vt;
};

extern void *web_page_get_element(void *arg0, s32 arg1);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_cpage_cpp[];

/* Gives focus to the first element that can take it when no element has it yet. */
void func_01EE74F0__pal(void *page)
{
    s32 i = 0;
    WebElement *first_focusable = 0;
    s32 has_focus = 0;

    for (; i < 0x100; i++) {
        WebElement *element;
        VTable *vt;

        if (web_page_get_element(page, i) == 0) {
            break;
        }
        element = web_page_get_element(page, i);
        vt = element->vt;
        if (vt->func_20(element) != 0) {
            has_focus = 1;
        } else {
            element = web_page_get_element(page, i);
            vt = element->vt;
            if (vt->func_28(element) != 0 && first_focusable == 0) {
                first_focusable = web_page_get_element(page, i);
            } else if (has_focus != 0) {
                element = web_page_get_element(page, i);
                vt = element->vt;
                if (vt->func_20(element) != 0) {
                    assert_fail(str_cpage_cpp, 0x488);
                }
            }
        }
    }

    if (first_focusable != 0 && has_focus == 0) {
        first_focusable->vt->func_18(first_focusable, 1);
    }
}

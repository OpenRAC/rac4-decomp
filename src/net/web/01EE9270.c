/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct WebElement WebElement;
typedef struct { char _p0[0x10]; s32 (*f10)(void *, s32); } Vt;
struct WebElement { char _p0[0x9C]; s32 f9C; };
typedef struct { char _p0[0xD8]; Vt *vt; } Obj;
typedef struct { char _p0[8]; WebElement *items[0x100]; } List;
typedef struct { char _p0[0x5B1C]; s32 f5B1C; char _p5B20[0x838]; List *list; } WebPage;

extern void func_01EE8044(WebPage *arg0, WebElement *arg1);
extern void func_01EE918C(WebPage *arg0);
extern void func_01EE936C(WebPage *arg0);
extern void func_01EED7A8(Obj *arg0);
extern s32 func_01EEE12C(void);
extern Obj *func_01EEE2DC(void);
extern s32 func_01EEFC44(s32 arg0);
extern void assert_fail(u8 *arg0, s32 arg1);
extern u8 D_0019B460[];

/* Finishes loading a page: records the first element's pending object, resets the input mapping
   when the page asks for it and notifies the factories. */
void func_01EE9270(WebPage *page) {
    WebElement **p = page->list->items;
    s32 i;
    s32 temp;
    Obj *input;

    if (p == NULL) {
        assert_fail(D_0019B460, 0x933);
    }
    i = 0;
loop:
    if (i >= 0x100) goto done;
    i++;
    {
        WebElement *element = *p++;
        if (element == NULL) goto done;
        if (page->f5B1C) goto loop;
        if (element->f9C) func_01EE8044(page, element);
    }
    goto loop;
done:
    temp = func_01EEFC44(func_01EEE12C());
    input = func_01EEE2DC();
    if (input->vt->f10(input, temp) == 0) {
        func_01EED7A8(func_01EEE2DC());
    }
    func_01EE936C(page);
    func_01EE918C(page);
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct QuickLinkTag QuickLinkTag;
typedef struct Table Table;
typedef struct Obj Obj;
struct Table {
    s32 f0, f4, f8;
    s32 (*button_pressed)(Obj *, s32, s32);
};
struct Obj {
    char _p0[0xD8];
    Table *vtable;
};
typedef struct {
    Table *vt;
} Sink;
typedef struct {
    s32 f0;
    Obj *input;
} UiWidgetContext;
struct QuickLinkTag {
    s32 element;
    char _p4[0x7C];
    UiWidgetContext *context;
    char _p84[0x30];
    s32 button;
    s32 href;
    s32 link_option;
};
typedef struct {
    char _p0[0x24];
    s32 f24;
} Link;
typedef struct {
    char _p0[0x5B10];
    s32 f5B10;
} Ctx;

extern Link *web_get_manager(QuickLinkTag *);
extern void web_manager_dispatch_event(Link *, s32, QuickLinkTag *);
extern s32 libc_strlen(s32) __attribute__((pure));
extern void web_page_open_address(Ctx *, s32, s32);
extern Sink *func_01EEE39C(void);
extern void assert_fail(void *, s32);
extern s32 str_quick_link_tag_cpp[];
extern s32 quick_link_empty_argument[];

/* The length of a request's text. */
static inline s32 text_length(s32 text) {
    return libc_strlen(text);
}

/* Runs the request of the object's kind; returns 0 once it has been handed on. */
s32 quick_link_tag_handle_input(QuickLinkTag *arg0, Ctx *arg1) {
    Obj *obj;
    Link *link;
    Sink *sink;

    obj = arg0->context->input;
    link = web_get_manager(arg0);
    if (arg0->element == 0) {
        assert_fail(str_quick_link_tag_cpp, 0x7B);
    }
    if (obj == 0) {
        assert_fail(str_quick_link_tag_cpp, 0x7C);
    }
    if (arg1 == 0) {
        assert_fail(str_quick_link_tag_cpp, 0x7D);
    }
    if (arg0->button == -1) {
        assert_fail(str_quick_link_tag_cpp, 0x82);
    }
    if (arg0->href == 0) {
        assert_fail(str_quick_link_tag_cpp, 0x88);
    }
    if (link->f24 == 0) {
        if (obj->vtable->button_pressed(obj, 0x11, (u16)arg0->button) != 0) {
            switch (arg0->button) {
            case 0x100: case 0x200:
                break;
            case 0x10:
                web_manager_dispatch_event(link, 1, arg0);
                break;
            case 0x40:
                web_manager_dispatch_event(link, 0, arg0);
                break;
            case 0x80:
                web_manager_dispatch_event(link, 2, arg0);
                break;
            case 0x20:
                web_manager_dispatch_event(link, 3, arg0);
                break;
            case 4:
                web_manager_dispatch_event(link, 6, arg0);
                break;
            case 1:
                web_manager_dispatch_event(link, 7, arg0);
                break;
            case 8:
                web_manager_dispatch_event(link, 4, arg0);
                break;
            case 2:
                web_manager_dispatch_event(link, 5, arg0);
                break;
            }
            if (arg1->f5B10 == 0) {
                if (text_length(arg0->href) != 0) {
                    web_page_open_address(arg1, arg0->href, arg0->link_option);
                    sink = func_01EEE39C();
                    sink->vt->button_pressed((Obj *)sink, 1, (s32)quick_link_empty_argument);
                }
                return 0;
            }
        }
    }
    return 1;
}

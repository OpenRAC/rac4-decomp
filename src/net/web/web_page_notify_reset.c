/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x28];
    void (*on_loaded)(Obj *);
} ObjVt;
struct Obj {
    ObjVt *vt;
};
typedef struct {
    s32 f0;
    Obj *items[1];
} PageListenerList;
extern PageListenerList *ui_factory_registry_get_instance(void);
extern u8 *web_get_manager(void);
extern char *web_get_prefixed_element_value();
extern s32 libc_strcmp(const char *, const char *);
extern s32 web_page_get_focused_value(s32);
extern char str_tournament_home[];
extern s32 web_page_last_focus_value;

/* Tells every factory of the list that the page is reset (slot 0x28), then keeps the focused value when the
   prefixed element's value is the tournament home page. */
void web_page_notify_reset(s32 page)
{
    PageListenerList *list = ui_factory_registry_get_instance();
    char *s;

    if (list->items[0] != NULL) {
        Obj **p = list->items;
        do {
            (*p)->vt->on_loaded(*p);
            p++;
        } while (*p != NULL);
    }

    s = web_get_prefixed_element_value(web_get_manager());
    if (s != NULL && libc_strcmp(s, str_tournament_home) == 0) {
        web_page_last_focus_value = web_page_get_focused_value(page);
    }
}

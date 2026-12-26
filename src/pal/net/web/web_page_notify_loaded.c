/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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
extern s32 web_page_loaded_focus_value;

/* Calls the virtual at 0x28 of every object of the null-terminated list, then refreshes the
   cached value when the current name equals the reference string. */
void web_page_notify_loaded(s32 page) {
    Obj **p;
    char *s;
    PageListenerList *l;

    l = ui_factory_registry_get_instance();
    if (l->items[0] != 0) {
        p = l->items;
        do {
            (*p)->vt->on_loaded(*p);
            p++;
        } while (*p != 0);
    }
    s = web_get_prefixed_element_value(web_get_manager());
    if (s != 0 && libc_strcmp(s, str_tournament_home) == 0) {
        web_page_loaded_focus_value = web_page_get_focused_value(page);
    }
}

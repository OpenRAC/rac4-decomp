/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_page_find_free_element_slot(void *arg0);
extern void web_page_set_pending_element(void *arg0, s32 arg1, s32 arg2);
extern s32 ui_factory_registry_get_instance(void);

extern u8 web_element_context_short[];

typedef struct {
    u8 pad0[0x18];
    s32 (*can_create)(void *, s32);
    void (*create)(void *, s32, s32 *, void *, void *);
} ElementFactoryVtable;

typedef struct {
    ElementFactoryVtable *vtable;
} ElementFactory;

/* Creates an element for `arg1` with the first element factory that accepts it and adds it to
   the page being built. */
/* Find the first matching handler in `ui_factory_registry_get_instance`'s table, create an instance, and register it. */
void web_page_create_element(void *page, s32 node) {
    ElementFactory **factories = (ElementFactory **)ui_factory_registry_get_instance();
    s32 i;

    for (i = 0; i < 0x80 && factories[i] != 0; i++) {
        ElementFactory *factory = factories[i];
        if (factory->vtable->can_create(factory, node) != 0) {
            s32 element = 0;
            factory->vtable->create(factory, node, &element, (void *)(*(u32 *)((u8 *)page + 0x635C) + 8), web_element_context_short);
            if (element != 0) {
                web_page_set_pending_element(page, web_page_find_free_element_slot(page), element);
            }
            return;
        }
    }
}

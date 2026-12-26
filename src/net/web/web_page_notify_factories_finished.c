#include "common.h"
#include "names/net.h"

/* Calls the method at +0x2C of each object in the null-terminated list that starts at +4 of the object `ui_factory_registry_get_instance` returns. */
extern void *ui_factory_registry_get_instance(void);
/* Calls the method at +0x2C of each registered element factory after the first word of the list. */
void web_page_notify_factories_finished(void) {
    void **p = (void **)ui_factory_registry_get_instance();
    void **e;
    void *f;
    if (p[1] != 0) {
        e = p + 1;
        do {
            p = (void **)*e;
            f = *p;
            f = ((void **)f)[11];
            e++;
            ((void (*)(void *))f)(p);
        } while ((f = *e) != 0);
    }
}

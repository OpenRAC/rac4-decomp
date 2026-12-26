/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 web_page_update_elements(s32 a0);
extern s32 ui_factory_registry_get_instance(void);

/* Updates the page's elements, then calls each element factory's per-frame method on it until
   one fails. */
/* Call a virtual method on each registered object until one fails. */
void web_manager_update_page(s32 a0, s32 page) {
    s32 i;
    s32 keep_going;
    s32 *p;
    s32 *q;

    i = 0;
    keep_going = web_page_update_elements(page);
    p = (s32 *)ui_factory_registry_get_instance();
    if (keep_going != 0 && *p != 0) {
        q = p;
        do {
            s32 *o = (s32 *)*q;
            q++;
            i++;
            keep_going = ((s32 (*)(s32 *, s32))((s32 *)*o)[0x10 / 4])(o, page);
        } while (i < 0x80 && keep_going != 0 && *q != 0);
    }
}

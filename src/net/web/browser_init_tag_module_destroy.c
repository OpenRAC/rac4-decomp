/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct { char _p0[8]; void (*destroy)(Type1 *, s32); } BrowserInitTagFactoryVtable;
struct Type1 { BrowserInitTagFactoryVtable *vt; };
extern Type1 *browser_init_tag_factory_instance;
/* Destroys the factory of the 0xB4-byte widget if it exists. */
void browser_init_tag_module_destroy(void) {
    if (browser_init_tag_factory_instance != NULL) {
        browser_init_tag_factory_instance->vt->destroy(browser_init_tag_factory_instance, 3);
        browser_init_tag_factory_instance = NULL;
    }
}

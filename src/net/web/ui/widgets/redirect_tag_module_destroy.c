/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RedirectTagFactory RedirectTagFactory;
typedef struct { char _p0[8]; void (*destroy)(RedirectTagFactory *, s32); } RedirectTagFactoryVtable;
struct RedirectTagFactory { RedirectTagFactoryVtable *vt; };
extern RedirectTagFactory *redirect_tag_factory_instance;
/* Destroys the single object held in `redirect_tag_factory_instance`, if any, and clears the pointer. */
void redirect_tag_module_destroy(void) {
    if (redirect_tag_factory_instance != NULL) {
        redirect_tag_factory_instance->vt->destroy(redirect_tag_factory_instance, 3);
        redirect_tag_factory_instance = NULL;
    }
}

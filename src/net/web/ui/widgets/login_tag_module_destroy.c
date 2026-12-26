/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TagFactory TagFactory;
typedef struct { char _p0[8]; void (*destroy)(TagFactory *, s32); } TagFactoryVtable;
struct TagFactory { TagFactoryVtable *vt; };
extern TagFactory *login_tag_factory_instance;
/* Destroys the single object held in `login_tag_factory_instance`, if any, and clears the pointer. */
void login_tag_module_destroy(void) {
    if (login_tag_factory_instance != NULL) {
        login_tag_factory_instance->vt->destroy(login_tag_factory_instance, 3);
        login_tag_factory_instance = NULL;
    }
}

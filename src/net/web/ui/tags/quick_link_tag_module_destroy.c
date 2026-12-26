/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TagFactory TagFactory;
typedef struct { char _p0[8]; void (*destroy)(TagFactory *, s32); } TagFactoryVtable;
struct TagFactory { TagFactoryVtable *vt; };
extern TagFactory *quick_link_tag_factory_instance;
/* Destroys this widget type's factory object, if it was created, and clears the pointer. */
void quick_link_tag_module_destroy(void) {
    if (quick_link_tag_factory_instance != NULL) {
        quick_link_tag_factory_instance->vt->destroy(quick_link_tag_factory_instance, 3);
        quick_link_tag_factory_instance = NULL;
    }
}

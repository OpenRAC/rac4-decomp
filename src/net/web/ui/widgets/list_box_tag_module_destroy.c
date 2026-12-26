/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TagFactory TagFactory;
typedef struct { char _p0[8]; void (*destroy)(TagFactory *, s32); } TagFactoryVtable;
struct TagFactory { TagFactoryVtable *vt; };
extern TagFactory *list_box_tag_factory_instance;
/* Destroys the single object held in `list_box_tag_factory_instance`, if any, and clears the pointer. */
void list_box_tag_module_destroy(void) {
    if (list_box_tag_factory_instance != NULL) {
        list_box_tag_factory_instance->vt->destroy(list_box_tag_factory_instance, 3);
        list_box_tag_factory_instance = NULL;
    }
}

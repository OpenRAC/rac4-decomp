/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TagFactory TagFactory;
typedef struct { char _p0[8]; void (*destroy)(TagFactory *, s32); } TagFactoryVtable;
struct TagFactory { TagFactoryVtable *vt; };
extern TagFactory *page_id_tag_factory_instance;
/* Destroys the single object held in `page_id_tag_factory_instance`, if any, and clears the pointer. */
void page_idtag_module_destroy(void) {
    if (page_id_tag_factory_instance != NULL) {
        page_id_tag_factory_instance->vt->destroy(page_id_tag_factory_instance, 3);
        page_id_tag_factory_instance = NULL;
    }
}

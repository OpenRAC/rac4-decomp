/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TagFactory TagFactory;
typedef struct { char _p0[8]; void (*destroy)(TagFactory *, s32); } TagFactoryVtable;
struct TagFactory { TagFactoryVtable *vt; };
extern TagFactory *data_tag_factory_instance;
/* Destroys the single object held in `data_tag_factory_instance`, if any, and clears the pointer. */
void data_tag_module_destroy(void) {
    if (data_tag_factory_instance != NULL) {
        data_tag_factory_instance->vt->destroy(data_tag_factory_instance, 3);
        data_tag_factory_instance = NULL;
    }
}

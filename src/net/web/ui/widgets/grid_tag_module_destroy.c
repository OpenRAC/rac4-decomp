/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct GridTagFactory GridTagFactory;
typedef struct { char _p0[8]; void (*destroy)(GridTagFactory *, s32); } GridTagFactoryVtable;
struct GridTagFactory { GridTagFactoryVtable *vt; };
extern GridTagFactory *grid_tag_factory_instance;
/* Destroys the single object held in `grid_tag_factory_instance`, if any, and clears the pointer. */
void grid_tag_module_destroy(void) {
    if (grid_tag_factory_instance != NULL) {
        grid_tag_factory_instance->vt->destroy(grid_tag_factory_instance, 3);
        grid_tag_factory_instance = NULL;
    }
}

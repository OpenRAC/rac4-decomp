/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TagFactory TagFactory;
typedef struct { char _p0[8]; void (*destroy)(TagFactory *, s32); } TagFactoryVtable;
struct TagFactory { TagFactoryVtable *vt; };
extern TagFactory *set_variable_tag_factory_instance;
/* Destroys this widget type's factory object, if it was created, and clears the pointer. */
void set_variable_tag_module_destroy(void) {
    if (set_variable_tag_factory_instance != NULL) {
        set_variable_tag_factory_instance->vt->destroy(set_variable_tag_factory_instance, 3);
        set_variable_tag_factory_instance = NULL;
    }
}

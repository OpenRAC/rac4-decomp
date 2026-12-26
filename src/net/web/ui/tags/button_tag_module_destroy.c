/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TagFactory TagFactory;
typedef struct { char _p0[8]; void (*destroy)(TagFactory *, s32); } TagFactoryVtable;
struct TagFactory { TagFactoryVtable *vt; };
extern TagFactory *button_tag_factory_instance;
/* Destroys this widget type's factory object, if it was created, and clears the pointer. */
void button_tag_module_destroy(void) {
    if (button_tag_factory_instance != NULL) {
        button_tag_factory_instance->vt->destroy(button_tag_factory_instance, 3);
        button_tag_factory_instance = NULL;
    }
}

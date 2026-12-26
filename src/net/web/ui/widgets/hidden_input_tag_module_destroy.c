/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HiddenInputTagFactory HiddenInputTagFactory;
typedef struct { char _p0[8]; void (*destroy)(HiddenInputTagFactory *, s32); } HiddenInputTagFactoryVtable;
struct HiddenInputTagFactory { HiddenInputTagFactoryVtable *vt; };
extern HiddenInputTagFactory *hidden_input_tag_factory_instance;
/* Destroys the single object held in `hidden_input_tag_factory_instance`, if any, and clears the pointer. */
void hidden_input_tag_module_destroy(void) {
    if (hidden_input_tag_factory_instance != NULL) {
        hidden_input_tag_factory_instance->vt->destroy(hidden_input_tag_factory_instance, 3);
        hidden_input_tag_factory_instance = NULL;
    }
}

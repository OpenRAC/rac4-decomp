/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SubmitInputTagFactory SubmitInputTagFactory;
typedef struct { char _p0[8]; void (*destroy)(SubmitInputTagFactory *, s32); } SubmitInputTagFactoryMethods;
struct SubmitInputTagFactory { SubmitInputTagFactoryMethods *vt; };
extern SubmitInputTagFactory *submit_input_tag_factory_instance;
/* Destroys the single object held in `submit_input_tag_factory_instance`, if any, and clears the pointer. */
void submit_input_tag_module_destroy(void) {
    if (submit_input_tag_factory_instance != NULL) {
        submit_input_tag_factory_instance->vt->destroy(submit_input_tag_factory_instance, 3);
        submit_input_tag_factory_instance = NULL;
    }
}

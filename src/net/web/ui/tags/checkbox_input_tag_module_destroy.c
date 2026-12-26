/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct CheckboxInputTagModule CheckboxInputTagModule;
typedef struct { char _p0[8]; void (*destroy)(CheckboxInputTagModule *, s32); } CheckboxInputTagModuleMethods;
struct CheckboxInputTagModule { CheckboxInputTagModuleMethods *vt; };
extern CheckboxInputTagModule *checkbox_input_tag_module;
/* Destroys the single checkbox input tag module if it exists. */
void checkbox_input_tag_module_destroy(void) {
    if (checkbox_input_tag_module != NULL) {
        checkbox_input_tag_module->vt->destroy(checkbox_input_tag_module, 3);
        checkbox_input_tag_module = NULL;
    }
}

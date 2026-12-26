/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RadioInputTagModule RadioInputTagModule;
typedef struct { char _p0[8]; void (*destroy)(RadioInputTagModule *, s32); } RadioInputTagModuleMethods;
struct RadioInputTagModule { RadioInputTagModuleMethods *vt; };
extern RadioInputTagModule *radio_input_tag_module;
/* Destroys the single radio input tag module if it exists. */
void radio_input_tag_module_destroy(void) {
    if (radio_input_tag_module != NULL) {
        radio_input_tag_module->vt->destroy(radio_input_tag_module, 3);
        radio_input_tag_module = NULL;
    }
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TextInputTagModule TextInputTagModule;
typedef struct { char _p0[8]; void (*destroy)(TextInputTagModule *, s32); } TextInputTagModuleMethods;
struct TextInputTagModule { TextInputTagModuleMethods *vt; };
extern TextInputTagModule *text_input_tag_module;
/* Destroys the single text input tag module if it exists. */
void text_input_tag_module_destroy(void) {
    if (text_input_tag_module != NULL) {
        text_input_tag_module->vt->destroy(text_input_tag_module, 3);
        text_input_tag_module = NULL;
    }
}

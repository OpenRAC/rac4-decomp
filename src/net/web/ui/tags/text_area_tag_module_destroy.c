/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TextAreaTagModule TextAreaTagModule;
typedef struct { char _p0[8]; void (*destroy)(TextAreaTagModule *, s32); } TextAreaTagModuleMethods;
struct TextAreaTagModule { TextAreaTagModuleMethods *vt; };
extern TextAreaTagModule *text_area_tag_module;
/* Destroys the single text area tag module if it exists. */
void text_area_tag_module_destroy(void) {
    if (text_area_tag_module != NULL) {
        text_area_tag_module->vt->destroy(text_area_tag_module, 3);
        text_area_tag_module = NULL;
    }
}

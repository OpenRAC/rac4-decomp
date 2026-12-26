/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct FormTagModule FormTagModule;
typedef struct { char _p0[8]; void (*destroy)(FormTagModule *, s32); } FormTagModuleMethods;
struct FormTagModule { FormTagModuleMethods *vt; };
extern FormTagModule *form_tag_module;
/* Destroys the single form tag module if it exists. */
void form_tag_module_destroy(void) {
    if (form_tag_module != NULL) {
        form_tag_module->vt->destroy(form_tag_module, 3);
        form_tag_module = NULL;
    }
}

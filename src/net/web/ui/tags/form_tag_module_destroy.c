/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct { char _p0[8]; void (*f8)(Type1 *, s32); } Type2;
struct Type1 { Type2 *vt; };
extern Type1 *form_tag_module;
/* Destroys the single form tag module if it exists. */
void form_tag_module_destroy(void) {
    if (form_tag_module != NULL) {
        form_tag_module->vt->f8(form_tag_module, 3);
        form_tag_module = NULL;
    }
}

/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct { char _p0[8]; void (*f8)(Type1 *, s32); } Type2;
struct Type1 { Type2 *vt; };
extern Type1 *text_input_tag_module;
/* Destroys the single text input tag module if it exists. */
void text_input_tag_module_destroy(void) {
    if (text_input_tag_module != NULL) {
        text_input_tag_module->vt->f8(text_input_tag_module, 3);
        text_input_tag_module = NULL;
    }
}

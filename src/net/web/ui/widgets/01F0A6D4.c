/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct { char _p0[8]; void (*f8)(Type1 *, s32); } Type2;
struct Type1 { Type2 *vt; };
extern Type1 *ui_form_handler_instance;
/* Destroys the form handler singleton if it exists. */
void func_01F0A6D4(void) {
    if (ui_form_handler_instance != NULL) {
        ui_form_handler_instance->vt->f8(ui_form_handler_instance, 3);
        ui_form_handler_instance = NULL;
    }
}

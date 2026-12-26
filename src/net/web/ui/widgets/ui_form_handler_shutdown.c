/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiFormHandler UiFormHandler;
typedef struct { char _p0[8]; void (*destroy)(UiFormHandler *, s32); } UiFormHandlerVtable;
struct UiFormHandler { UiFormHandlerVtable *vt; };
extern UiFormHandler *ui_form_handler_instance;
/* Destroys the form handler singleton if it exists. */
void ui_form_handler_shutdown(void) {
    if (ui_form_handler_instance != NULL) {
        ui_form_handler_instance->vt->destroy(ui_form_handler_instance, 3);
        ui_form_handler_instance = NULL;
    }
}

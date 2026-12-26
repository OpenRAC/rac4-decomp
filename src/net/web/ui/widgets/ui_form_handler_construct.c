/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiFormHandler {
    s32 *vtable;
    char _p4[0x204];
    s32 f208;
    s32 f20C;
    s32 f210;
} UiFormHandler;

extern s32 ui_form_handler_vtable[];

/* Constructs a form handler: sets its class table and clears three words. */
void ui_form_handler_construct(UiFormHandler *handler) {
    handler->vtable = ui_form_handler_vtable;
    handler->f208 = 0;
    handler->f20C = 0;
    handler->f210 = 0;
}

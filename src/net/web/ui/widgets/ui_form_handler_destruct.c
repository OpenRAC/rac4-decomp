/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiFormHandler UiFormHandler;
struct UiFormHandler {
    void *vtable;
    char _p4[0x204];
    s32 f208;
};

s32 web_get_heap();
s32 heap_free(s32, s32);
s32 ui_form_handler_free(void *);
extern s32 D_0016FF28[];
extern s32 ui_form_handler_vtable[];

/* Destroys a form handler: frees its buffer at 0x208, and frees the handler itself when bit 0 of
   `flags` is set. */
void ui_form_handler_destruct(UiFormHandler *handler, s32 flags) {
    handler->vtable = ui_form_handler_vtable;
    if (handler->f208 != 0) {
        heap_free(web_get_heap(), handler->f208);
    }
    handler->vtable = D_0016FF28;
    if (flags & 1) {
        ui_form_handler_free(handler);
    }
}

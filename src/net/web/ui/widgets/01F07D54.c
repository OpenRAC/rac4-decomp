/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern u8 web_response_handler_vtable;

/* Sets the object's virtual table to `web_response_handler_vtable`. */
void func_01F07D54(void **self) {
    *self = &web_response_handler_vtable;
}

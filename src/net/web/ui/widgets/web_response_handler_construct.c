/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 web_response_handler_vtable;

/* Sets the object's virtual table to `web_response_handler_vtable`. */
void web_response_handler_construct(void **self) {
    *self = &web_response_handler_vtable;
}

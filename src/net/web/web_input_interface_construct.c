/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 web_input_interface_vtable;

/* Sets the object's method table to `web_input_interface_vtable`. */
void web_input_interface_construct(void **object) {
    *object = &web_input_interface_vtable;
}

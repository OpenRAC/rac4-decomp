/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern u8 web_input_interface_vtable;

/* Sets the object's method table to `web_input_interface_vtable`. */
void func_01EED5A8(void **object) {
    *object = &web_input_interface_vtable;
}

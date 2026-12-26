/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 http_connection_base_vtable;

/* Sets the object's virtual table to `http_connection_base_vtable`. */
void http_connection_base_construct(void **self) {
    *self = &http_connection_base_vtable;
}

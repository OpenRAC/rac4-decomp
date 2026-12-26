/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"
extern void web_response_handler_construct(void **a0);
extern u8 xml_message_handler_vtable[];

// Calls `web_response_handler_construct` with the pointer, then stores the address of `xml_message_handler_vtable` through it.
void xml_message_handler_construct(void **a0) {
    web_response_handler_construct(a0);
    *a0 = xml_message_handler_vtable;
}

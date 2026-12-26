/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
extern void web_response_handler_construct(void **a0);
extern u8 D_00170EF0[];

// Calls `web_response_handler_construct` with the pointer, then stores the address of D_00170EF0 through it.
void svml_message_handler_construct(void **a0) {
    web_response_handler_construct(a0);
    *a0 = D_00170EF0;
}
